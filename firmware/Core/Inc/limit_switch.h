/* Debounced slider end-of-travel switches on LIMIT_SW. */
#ifndef LIMIT_SWITCH_H
#define LIMIT_SWITCH_H

#include <stdbool.h>

/* Consecutive 1 kHz samples needed to change state. I react to a press
 * faster than to a release, since a late press costs travel. */
#define LIMIT_SWITCH_PRESS_TICKS    2U
#define LIMIT_SWITCH_RELEASE_TICKS  5U

/* Take the pin as it is right now as the starting state. */
void limit_switch_init(void);

/* Sample the pin. Call once per tick. */
void limit_switch_update(void);

/* True when either switch is pressed or the loop is broken. The two switches
 * are in series, so the pin cannot say which end it is. */
bool limit_switch_is_pressed(void);

#endif /* LIMIT_SWITCH_H */
