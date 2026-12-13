/* Interface between the application shell and the controller. */
#ifndef CONTROL_H
#define CONTROL_H

#include <stdbool.h>
#include <stdint.h>

#include "imu.h"
#include "vesc_can.h"

/* Everything the shell measured this tick. */
typedef struct {
    uint32_t tick;              /* counts up by one per control tick */
    float    dt_s;              /* nominal tick period */
    bool     armed;             /* outputs are only applied while this is true */
    uint32_t faults;            /* APP_FAULT_* bits, 0 = none */

    imu_sample_t imu;           /* robot axes (after the remap in imu.c) */
    bool     imu_ok;            /* false: imu holds the last good sample */

    int32_t  slider_counts;
    float    slider_pos_m;
    float    slider_vel_mps;
    float    slider_current_a;  /* magnitude only */
    bool     limit_pressed;     /* a limit switch is pressed or its wire is open */

    float    battery_v;
    bool     battery_low;

    vesc_status_t vesc;         /* latest wheel controller status */
    bool     vesc_ok;           /* false: no status frame within the timeout */
} sensors_t;

/* What the controller wants this tick. */
typedef struct {
    float wheel_current_a;      /* wheel motor current in amps */
    float slider_cmd;           /* slider motor command, -1 to +1 */
} commands_t;

/* Called once per tick, armed or not. */
void control_step(const sensors_t *in, commands_t *out);

#endif /* CONTROL_H */
