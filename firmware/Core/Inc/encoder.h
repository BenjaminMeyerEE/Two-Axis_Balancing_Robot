/* Slider position from the quadrature encoder on TIM4. */
#ifndef ENCODER_H
#define ENCODER_H

#include <stdbool.h>
#include <stdint.h>

/* Set to -1 if the position counts the wrong way. */
#define ENCODER_SIGN                (+1)

/* 48 counts per motor rev x 4.4:1 gearbox, all four edges counted. */
#define ENCODER_COUNTS_PER_REV      211.2f

/* 20-tooth GT2 pulley, 2 mm pitch: 40 mm of belt per output rev. */
#define ENCODER_M_PER_REV           0.040f

#define ENCODER_M_PER_COUNT         (ENCODER_M_PER_REV / ENCODER_COUNTS_PER_REV)

/* encoder_update() has to be called at this rate. */
#define ENCODER_UPDATE_HZ           1000.0f

/* Velocity is the position change over this many updates. One count per
 * update is already 0.19 m/s, so a one-tick difference is very coarse. Ten
 * ticks gives 0.019 m/s steps for about 5 ms of lag. Set to 1 for the raw
 * tick-to-tick difference. */
#define ENCODER_VEL_WINDOW          10U

/* Start the counter. Returns false if the timer did not start. */
bool encoder_init(void);

/* Fold the 16-bit counter into the 32-bit position. Call once per tick. */
void encoder_update(void);

int32_t encoder_get_counts(void);
float encoder_get_position_m(void);
float encoder_get_velocity_mps(void);

/* The travel direction only flips after this many counts the other way
 * (6 counts = 1.14 mm), so a count or two of spring-back does not flip it. */
#define ENCODER_DIR_MIN_COUNTS      6

/* +1 or -1 for the way the slider last traveled, or 0 if it has not yet
 * moved ENCODER_DIR_MIN_COUNTS one way since boot. */
int8_t encoder_get_travel_direction(void);

/* Counts moved since boot. Unlike the position this is not changed by
 * encoder_set_position_m(), so it is safe for measuring distances. */
int32_t encoder_get_travel_counts(void);

/* Make the current position read as the given value (for homing). */
void encoder_set_position_m(float position_m);

#endif /* ENCODER_H */
