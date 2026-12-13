/* VESC wheel motor controller over classic CAN on FDCAN1. */
#ifndef VESC_CAN_H
#define VESC_CAN_H

#include <stdbool.h>
#include <stdint.h>

/* Has to match the controller id set in VESC Tool (App Settings, General).
 * The VESC also has to be set to 500 kbit/s and to send status messages
 * 1, 4 and 5 at 20 Hz or faster, or the app will call it silent. */
#define VESC_CAN_ID         0U

typedef enum {
    VESC_CAN_OK = 0,
    VESC_CAN_ERR_HAL,       /* a HAL call failed or the bus was never started */
    VESC_CAN_ERR_TX_FULL    /* nobody is acknowledging and the Tx FIFO is full */
} vesc_can_status_t;

typedef struct {
    /* status 1 */
    float   erpm;           /* electrical rpm; divide by pole pairs for shaft rpm */
    float   current_a;      /* motor current */
    float   duty;           /* -1 to +1 */
    /* status 4 */
    float   temp_fet_c;
    float   temp_motor_c;
    float   current_in_a;   /* battery side current */
    float   pid_pos_deg;
    /* status 5 */
    int32_t tachometer;     /* raw VESC tachometer counts */
    float   v_in;           /* input voltage */

    uint32_t last_rx_tick;  /* HAL_GetTick() at the last status frame of any kind */
    uint32_t rx_count;      /* status frames seen since boot; 0 = never heard */
} vesc_status_t;

/* Accept extended-id frames into Rx FIFO 0 and start the bus. */
vesc_can_status_t vesc_can_init(void);

/* Motor current in amps, sign sets the direction of torque. */
vesc_can_status_t vesc_can_set_current(float amps);

/* Regenerative braking current in amps (magnitude). */
vesc_can_status_t vesc_can_set_brake_current(float amps);

/* Speed loop inside the VESC, in electrical rpm. */
vesc_can_status_t vesc_can_set_rpm(float erpm);

/* Cancel every command still waiting in the Tx FIFO, so an old one cannot go
 * out later. */
void vesc_can_abort_tx(void);

/* Copy the latest status out with interrupts masked for the copy. */
void vesc_can_get_status(vesc_status_t *out);

/* True if the copy holds a frame newer than timeout_ms. Take the copy first
 * and call this right after, so the tick I read here is never older than it. */
bool vesc_can_status_is_fresh(const vesc_status_t *s, uint32_t timeout_ms);

/* Bus-off recovery. Call now and then from the main loop (every 100 ms is plenty). */
void vesc_can_service(void);

/* Commands I could not queue, and bus-off events, since boot. */
uint32_t vesc_can_tx_dropped(void);
uint32_t vesc_can_bus_off_count(void);

#endif /* VESC_CAN_H */
