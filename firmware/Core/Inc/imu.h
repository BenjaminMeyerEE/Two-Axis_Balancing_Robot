/* ICM-42688-P accel/gyro on SPI1 with data-ready on INT1. */
#ifndef IMU_H
#define IMU_H

#include <stdint.h>

/* Accel full scale in g: 4 or 8.
 * I use 8 g. At 8 g one count is 0.24 mg, already well under the sensor
 * noise, so 4 g would not buy any real resolution. What 8 g does buy is
 * headroom: motor vibration and bumps on top of gravity clip later, and a
 * clipped accel signal biases any tilt estimate built on it. */
#define IMU_ACCEL_FS_G      8

#define IMU_GYRO_FS_DPS     2000

typedef enum {
    IMU_OK = 0,
    IMU_ERR_SPI,        /* the HAL SPI call failed */
    IMU_ERR_WHO_AM_I,   /* wrong or no answer to WHO_AM_I */
    IMU_ERR_CONFIG,     /* a register did not read back as written */
    IMU_ERR_NO_DATA,    /* burst all 0x00 or 0xFF, or an axis at its reset value */
    IMU_ERR_NOT_READY   /* imu_init has not succeeded */
} imu_status_t;

typedef struct {
    float accel_mps2[3];    /* x, y, z in m/s^2 */
    float gyro_rps[3];      /* x, y, z in rad/s */
    float temp_c;           /* die temperature in deg C */
} imu_sample_t;

/* Reset and configure the sensor. Blocks for about 60 ms. */
imu_status_t imu_init(void);

/* Read one sample in the sensor's own axes. */
imu_status_t imu_read(imu_sample_t *out);

/* Apply the axis map in imu.c (sensor axes to robot axes). */
void imu_remap(const imu_sample_t *in, imu_sample_t *out);

/* Call from the INT1 EXTI handler. */
void imu_drdy_isr(void);

/* Number of data-ready pulses seen since boot. */
uint32_t imu_drdy_count(void);

#endif /* IMU_H */
