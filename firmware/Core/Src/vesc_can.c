/* VESC wheel motor controller over classic CAN on FDCAN1. */
#include "vesc_can.h"
#include "main.h"

#include <math.h>

extern FDCAN_HandleTypeDef hfdcan1;

/* Packet ids from the VESC firmware (CAN_PACKET_ID in datatypes.h).
 * The extended id is (packet << 8) | controller id, payload is big-endian. */
#define PACKET_SET_CURRENT          1U
#define PACKET_SET_CURRENT_BRAKE    2U
#define PACKET_SET_RPM              3U
#define PACKET_STATUS               9U
#define PACKET_STATUS_2             14U
#define PACKET_STATUS_3             15U
#define PACKET_STATUS_4             16U
#define PACKET_STATUS_5             27U
#define PACKET_STATUS_6             58U

/* Scaling used on the wire. */
#define CURRENT_CMD_SCALE           1000.0f     /* amps to mA */
#define STATUS_CURRENT_SCALE        10.0f
#define STATUS_DUTY_SCALE           1000.0f
#define STATUS_TEMP_SCALE           10.0f
#define STATUS_PID_POS_SCALE        50.0f
#define STATUS_VIN_SCALE            10.0f

/* Only here to keep the float to integer conversion in range. The real
 * current limits live in the VESC and in the app. */
#define MAX_CURRENT_A               200.0f
#define MAX_ERPM                    200000.0f

/* A classic frame carries at most 8 bytes, but a DLC above 8 makes the HAL
 * copy more than that, so I give it room for the largest frame it knows. */
#define RX_BUF_LEN                  64U

static volatile vesc_status_t status;
static bool started;
static uint32_t tx_dropped;
static uint32_t bus_off_count;

static float clamp_finite(float x, float limit)
{
    if (!isfinite(x)) {
        return 0.0f;
    }
    if (x > limit) {
        return limit;
    }
    if (x < -limit) {
        return -limit;
    }
    return x;
}

static int32_t round_to_i32(float x)
{
    return (int32_t)(x >= 0.0f ? x + 0.5f : x - 0.5f);
}

static int32_t get_i32(const uint8_t *p)
{
    return (int32_t)(((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
                     ((uint32_t)p[2] << 8) | (uint32_t)p[3]);
}

static int16_t get_i16(const uint8_t *p)
{
    return (int16_t)(((uint16_t)p[0] << 8) | p[1]);
}

static vesc_can_status_t send_i32(uint32_t packet, int32_t value)
{
    FDCAN_TxHeaderTypeDef hdr = { 0 };
    uint32_t u = (uint32_t)value;
    uint8_t data[4];

    if (!started) {
        return VESC_CAN_ERR_HAL;
    }

    hdr.Identifier = (packet << 8) | VESC_CAN_ID;
    hdr.IdType = FDCAN_EXTENDED_ID;
    hdr.TxFrameType = FDCAN_DATA_FRAME;
    hdr.DataLength = FDCAN_DLC_BYTES_4;
    hdr.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    hdr.BitRateSwitch = FDCAN_BRS_OFF;
    hdr.FDFormat = FDCAN_CLASSIC_CAN;
    hdr.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    hdr.MessageMarker = 0U;

    data[0] = (uint8_t)(u >> 24);
    data[1] = (uint8_t)(u >> 16);
    data[2] = (uint8_t)(u >> 8);
    data[3] = (uint8_t)u;

    /* With the VESC off nothing acknowledges and the FIFO stays full.
     * I drop the command instead of waiting. */
    if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) == 0U) {
        tx_dropped++;
        return VESC_CAN_ERR_TX_FULL;
    }
    if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &hdr, data) != HAL_OK) {
        tx_dropped++;
        return VESC_CAN_ERR_HAL;
    }
    return VESC_CAN_OK;
}

vesc_can_status_t vesc_can_init(void)
{
    started = false;

    /* CubeMX sets up no filters, so every frame counts as non-matching.
     * I let non-matching extended frames into FIFO 0 and reject the rest. */
    if (HAL_FDCAN_ConfigGlobalFilter(&hfdcan1, FDCAN_REJECT, FDCAN_ACCEPT_IN_RX_FIFO0,
                                     FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE) != HAL_OK) {
        return VESC_CAN_ERR_HAL;
    }
    if (HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0U) != HAL_OK) {
        return VESC_CAN_ERR_HAL;
    }
    if (HAL_FDCAN_Start(&hfdcan1) != HAL_OK) {
        return VESC_CAN_ERR_HAL;
    }

    started = true;
    return VESC_CAN_OK;
}

vesc_can_status_t vesc_can_set_current(float amps)
{
    amps = clamp_finite(amps, MAX_CURRENT_A);
    return send_i32(PACKET_SET_CURRENT, round_to_i32(amps * CURRENT_CMD_SCALE));
}

vesc_can_status_t vesc_can_set_brake_current(float amps)
{
    amps = clamp_finite(amps, MAX_CURRENT_A);
    return send_i32(PACKET_SET_CURRENT_BRAKE, round_to_i32(amps * CURRENT_CMD_SCALE));
}

vesc_can_status_t vesc_can_set_rpm(float erpm)
{
    erpm = clamp_finite(erpm, MAX_ERPM);
    return send_i32(PACKET_SET_RPM, round_to_i32(erpm));
}

void vesc_can_abort_tx(void)
{
    if (!started) {
        return;
    }

    /* The G4 has three Tx buffers. A frame already on the wire finishes or
     * fails first; nothing is retried after that. */
    (void)HAL_FDCAN_AbortTxRequest(&hfdcan1,
                                   FDCAN_TX_BUFFER0 | FDCAN_TX_BUFFER1 | FDCAN_TX_BUFFER2);
}

void vesc_can_get_status(vesc_status_t *out)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    *out = status;
    __set_PRIMASK(primask);
}

bool vesc_can_status_is_fresh(const vesc_status_t *s, uint32_t timeout_ms)
{
    if (s->rx_count == 0U) {
        return false;
    }
    return (HAL_GetTick() - s->last_rx_tick) <= timeout_ms;
}

void vesc_can_service(void)
{
    FDCAN_ProtocolStatusTypeDef ps;

    if (!started) {
        return;
    }
    if (HAL_FDCAN_GetProtocolStatus(&hfdcan1, &ps) != HAL_OK || ps.BusOff == 0U) {
        return;
    }

    /* Bus-off parks the peripheral in init mode and it stays there until told
     * otherwise. Stop then start is the HAL way back onto the bus. */
    bus_off_count++;
    if (HAL_FDCAN_Stop(&hfdcan1) == HAL_OK) {
        (void)HAL_FDCAN_Start(&hfdcan1);
    }
}

uint32_t vesc_can_tx_dropped(void)
{
    return tx_dropped;
}

uint32_t vesc_can_bus_off_count(void)
{
    return bus_off_count;
}

/* Runs in the FDCAN interrupt. */
static void handle_frame(const FDCAN_RxHeaderTypeDef *hdr, const uint8_t *d)
{
    if (hdr->IdType != FDCAN_EXTENDED_ID || hdr->RxFrameType != FDCAN_DATA_FRAME) {
        return;
    }
    if ((hdr->Identifier & 0xFFU) != VESC_CAN_ID) {
        return;
    }

    switch (hdr->Identifier >> 8) {
    case PACKET_STATUS:
        if (hdr->DataLength < FDCAN_DLC_BYTES_8) {
            return;
        }
        status.erpm = (float)get_i32(&d[0]);
        status.current_a = (float)get_i16(&d[4]) / STATUS_CURRENT_SCALE;
        status.duty = (float)get_i16(&d[6]) / STATUS_DUTY_SCALE;
        break;

    case PACKET_STATUS_4:
        if (hdr->DataLength < FDCAN_DLC_BYTES_8) {
            return;
        }
        status.temp_fet_c = (float)get_i16(&d[0]) / STATUS_TEMP_SCALE;
        status.temp_motor_c = (float)get_i16(&d[2]) / STATUS_TEMP_SCALE;
        status.current_in_a = (float)get_i16(&d[4]) / STATUS_CURRENT_SCALE;
        status.pid_pos_deg = (float)get_i16(&d[6]) / STATUS_PID_POS_SCALE;
        break;

    case PACKET_STATUS_5:
        /* Six bytes are used; newer firmware pads the frame to eight. */
        if (hdr->DataLength < FDCAN_DLC_BYTES_6) {
            return;
        }
        status.tachometer = get_i32(&d[0]);
        status.v_in = (float)get_i16(&d[4]) / STATUS_VIN_SCALE;
        break;

    case PACKET_STATUS_2:
    case PACKET_STATUS_3:
    case PACKET_STATUS_6:
        /* Not parsed, but they still show the VESC is alive. */
        break;

    default:
        return;
    }

    status.last_rx_tick = HAL_GetTick();
    status.rx_count++;
}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
    FDCAN_RxHeaderTypeDef hdr;
    uint8_t data[RX_BUF_LEN];

    if (hfdcan->Instance != FDCAN1 || (RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) == 0U) {
        return;
    }

    /* I empty the FIFO here; it only holds three frames. */
    while (HAL_FDCAN_GetRxFifoFillLevel(hfdcan, FDCAN_RX_FIFO0) > 0U) {
        if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &hdr, data) != HAL_OK) {
            break;
        }
        handle_frame(&hdr, data);
    }
}
