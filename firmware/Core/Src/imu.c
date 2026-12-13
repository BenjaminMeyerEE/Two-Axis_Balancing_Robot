/* ICM-42688-P accel/gyro on SPI1 with data-ready on INT1. */
#include "imu.h"
#include "main.h"

#include <stdbool.h>

extern SPI_HandleTypeDef hspi1;

/* User bank 0 registers. */
#define REG_DEVICE_CONFIG       0x11U
#define REG_INT_CONFIG          0x14U
#define REG_TEMP_DATA1          0x1DU   /* temp, accel xyz, gyro xyz follow, high byte first */
#define REG_PWR_MGMT0           0x4EU
#define REG_GYRO_CONFIG0        0x4FU
#define REG_ACCEL_CONFIG0       0x50U
#define REG_INT_CONFIG1         0x64U
#define REG_INT_SOURCE0         0x65U
#define REG_WHO_AM_I            0x75U
#define REG_BANK_SEL            0x76U

#define SPI_READ                0x80U   /* top bit of the address byte */

#define WHO_AM_I_VALUE          0x47U

#define DEVICE_CONFIG_SOFT_RESET    0x01U

/* INT_CONFIG: INT1 active high (bit 0), push-pull (bit 1), pulsed (bit 2 = 0). */
#define INT_CONFIG_INT1_ACTIVE_HIGH 0x01U
#define INT_CONFIG_INT1_PUSH_PULL   0x02U

/* INT_CONFIG1: bit 4 (INT_ASYNC_RESET) resets to 1 and has to be cleared for
 * the INT pins to work. Bits 6 and 5 stay 0: 100 us pulse, normal de-assert. */
#define INT_CONFIG1_VALUE           0x00U

#define INT_SOURCE0_UI_DRDY_INT1_EN 0x08U

/* PWR_MGMT0: gyro (bits 3:2) and accel (bits 1:0) both 11 = low noise. */
#define PWR_MGMT0_GYRO_LN           0x0CU
#define PWR_MGMT0_ACCEL_LN          0x03U

/* GYRO_CONFIG0 / ACCEL_CONFIG0: full scale in bits 7:5, rate in bits 3:0. */
#define ODR_1KHZ                    0x06U
#define GYRO_FS_SEL_2000DPS         0x00U

#if IMU_ACCEL_FS_G == 8
#define ACCEL_FS_SEL                0x20U
#elif IMU_ACCEL_FS_G == 4
#define ACCEL_FS_SEL                0x40U
#else
#error "IMU_ACCEL_FS_G must be 4 or 8"
#endif

#if IMU_GYRO_FS_DPS != 2000
#error "only the 2000 dps gyro range is set up here"
#endif

#define BURST_LEN               14U     /* temp(2) + accel(6) + gyro(6) */
#define SPI_TIMEOUT_MS          2U

#define RESET_WAIT_MS           3U      /* the part needs 1 ms after a soft reset */
#define STARTUP_WAIT_MS         50U     /* gyro needs up to 45 ms after turn-on */

#define STANDARD_GRAVITY        9.80665f
#define DEG_TO_RAD              0.017453292f

#define ACCEL_SCALE     ((float)IMU_ACCEL_FS_G * STANDARD_GRAVITY / 32768.0f)
#define GYRO_SCALE      ((float)IMU_GYRO_FS_DPS * DEG_TO_RAD / 32768.0f)
#define RAW_INVALID     (-32768)
#define TEMP_LSB_PER_C  132.48f
#define TEMP_OFFSET_C   25.0f

/* Robot axis i = sign * sensor axis src.
 * This is identity: robot axes equal sensor axes. The board is mounted turned
 * 180 degrees about the vertical axis relative to its drawing, so the signs
 * below still have to be set on the real board. */
typedef struct {
    uint8_t src;    /* sensor axis index: 0 = x, 1 = y, 2 = z */
    int8_t  sign;   /* +1 or -1 */
} axis_map_t;

static const axis_map_t axis_map[3] = {
    { 0, +1 },  /* robot x */
    { 1, +1 },  /* robot y */
    { 2, +1 },  /* robot z */
};

static bool ready;
static volatile uint32_t drdy_count;

static HAL_StatusTypeDef spi_xfer(const uint8_t *tx, uint8_t *rx, uint16_t len)
{
    HAL_StatusTypeDef st;

    HAL_GPIO_WritePin(IMU_CS_GPIO_Port, IMU_CS_Pin, GPIO_PIN_RESET);
    st = HAL_SPI_TransmitReceive(&hspi1, tx, rx, len, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(IMU_CS_GPIO_Port, IMU_CS_Pin, GPIO_PIN_SET);

    return st;
}

static HAL_StatusTypeDef write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { reg, val };
    uint8_t rx[2];

    return spi_xfer(tx, rx, 2U);
}

static HAL_StatusTypeDef read_reg(uint8_t reg, uint8_t *val)
{
    uint8_t tx[2] = { (uint8_t)(reg | SPI_READ), 0U };
    uint8_t rx[2] = { 0U, 0U };
    HAL_StatusTypeDef st = spi_xfer(tx, rx, 2U);

    *val = rx[1];
    return st;
}

static imu_status_t write_verified(uint8_t reg, uint8_t val)
{
    uint8_t back;

    if (write_reg(reg, val) != HAL_OK || read_reg(reg, &back) != HAL_OK) {
        return IMU_ERR_SPI;
    }
    return (back == val) ? IMU_OK : IMU_ERR_CONFIG;
}

static int16_t be16(const uint8_t *p)
{
    return (int16_t)(((uint16_t)p[0] << 8) | p[1]);
}

imu_status_t imu_init(void)
{
    static const struct {
        uint8_t reg;
        uint8_t val;
    } config[] = {
        { REG_GYRO_CONFIG0,  GYRO_FS_SEL_2000DPS | ODR_1KHZ },
        { REG_ACCEL_CONFIG0, ACCEL_FS_SEL | ODR_1KHZ },
        { REG_INT_CONFIG,    INT_CONFIG_INT1_ACTIVE_HIGH | INT_CONFIG_INT1_PUSH_PULL },
        { REG_INT_CONFIG1,   INT_CONFIG1_VALUE },
        { REG_INT_SOURCE0,   INT_SOURCE0_UI_DRDY_INT1_EN },
    };
    imu_status_t st;
    uint8_t who = 0U;

    ready = false;

    /* Make sure I am in bank 0, then reset to a known state. */
    if (write_reg(REG_BANK_SEL, 0U) != HAL_OK ||
        write_reg(REG_DEVICE_CONFIG, DEVICE_CONFIG_SOFT_RESET) != HAL_OK) {
        return IMU_ERR_SPI;
    }
    HAL_Delay(RESET_WAIT_MS);

    if (read_reg(REG_WHO_AM_I, &who) != HAL_OK) {
        return IMU_ERR_SPI;
    }
    if (who != WHO_AM_I_VALUE) {
        return IMU_ERR_WHO_AM_I;
    }

    /* I set ranges, rates and the interrupt while the sensors are still off. */
    for (uint32_t i = 0U; i < sizeof(config) / sizeof(config[0]); i++) {
        st = write_verified(config[i].reg, config[i].val);
        if (st != IMU_OK) {
            return st;
        }
    }

    /* Sensors on last. No register writes are allowed for 200 us after this,
     * and the gyro output is not valid until it has spun up. */
    st = write_verified(REG_PWR_MGMT0, PWR_MGMT0_GYRO_LN | PWR_MGMT0_ACCEL_LN);
    if (st != IMU_OK) {
        return st;
    }
    HAL_Delay(STARTUP_WAIT_MS);

    ready = true;
    return IMU_OK;
}

imu_status_t imu_read(imu_sample_t *out)
{
    uint8_t tx[1U + BURST_LEN] = { REG_TEMP_DATA1 | SPI_READ };
    uint8_t rx[1U + BURST_LEN];
    const uint8_t *d = &rx[1];
    uint8_t all_and = 0xFFU;
    uint8_t all_or = 0x00U;

    if (!ready) {
        return IMU_ERR_NOT_READY;
    }

    /* I read the whole burst in one transfer so the sample is consistent. */
    if (spi_xfer(tx, rx, (uint16_t)sizeof(tx)) != HAL_OK) {
        return IMU_ERR_SPI;
    }

    /* SPI has no acknowledge. A dead or unplugged sensor shows up as a data
     * line stuck low or high, which a live one never produces on all 14 bytes. */
    for (uint32_t i = 0U; i < BURST_LEN; i++) {
        all_and &= d[i];
        all_or |= d[i];
    }
    if (all_and == 0xFFU || all_or == 0x00U) {
        return IMU_ERR_NO_DATA;
    }

    /* -32768 is what the data registers hold after a reset, so a sensor that
     * browned out and lost its setup reads like this. A real reading only
     * gets here by clipping at negative full scale, which is no use either. */
    for (uint32_t i = 0U; i < 6U; i++) {
        if (be16(&d[2U + 2U * i]) == RAW_INVALID) {
            return IMU_ERR_NO_DATA;
        }
    }

    out->temp_c = (float)be16(&d[0]) / TEMP_LSB_PER_C + TEMP_OFFSET_C;
    for (uint32_t i = 0U; i < 3U; i++) {
        out->accel_mps2[i] = (float)be16(&d[2U + 2U * i]) * ACCEL_SCALE;
        out->gyro_rps[i] = (float)be16(&d[8U + 2U * i]) * GYRO_SCALE;
    }

    return IMU_OK;
}

void imu_remap(const imu_sample_t *in, imu_sample_t *out)
{
    for (uint32_t i = 0U; i < 3U; i++) {
        out->accel_mps2[i] = (float)axis_map[i].sign * in->accel_mps2[axis_map[i].src];
        out->gyro_rps[i] = (float)axis_map[i].sign * in->gyro_rps[axis_map[i].src];
    }
    out->temp_c = in->temp_c;
}

void imu_drdy_isr(void)
{
    drdy_count++;
}

uint32_t imu_drdy_count(void)
{
    return drdy_count;   /* one aligned 32-bit load, atomic on this core */
}
