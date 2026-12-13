/* Slider motor through the DRV8874 in PH/EN mode (PWM on TIM1 CH1). */
#ifndef SLIDER_MOTOR_H
#define SLIDER_MOTOR_H

#include <stdbool.h>

/* Set to -1 if a positive command moves the slider the negative way.
 * A positive command has to move the encoder position positive, because the
 * limit switch logic in the app compares the two signs. */
#define SLIDER_MOTOR_SIGN       (+1)

/* The DRV8874 needs 1 ms (tWAKE) after nSLEEP goes high. The HAL tick is
 * 1 ms coarse, so I wait for two tick edges to be sure of one full ms. */
#define SLIDER_MOTOR_WAKE_MS    2U

/* Last-resort stop for the fault handlers: driver asleep and zero duty with
 * plain register writes, no HAL calls. Needs main.h included first. */
#define SLIDER_MOTOR_KILL()                                 \
    do {                                                    \
        MOTOR_NSLEEP_GPIO_Port->BRR = MOTOR_NSLEEP_Pin;     \
        TIM1->CCR1 = 0U;                                    \
    } while (0)

/* Start the PWM at zero duty with the driver asleep. Returns false if the
 * timer did not start. */
bool slider_motor_init(void);

/* Wake the driver. Commands are ignored until the wake-up time has passed;
 * nothing here blocks. */
void slider_motor_enable(void);

/* Zero the duty and put the driver to sleep. Asleep the outputs are
 * high-impedance, so the motor coasts. */
void slider_motor_disable(void);

/* True once the driver is awake and taking commands. */
bool slider_motor_is_ready(void);

/* Command from -1 to +1, clamped. Zero while enabled is a brake (both
 * outputs low), not a coast. */
void slider_motor_set(float command);

#endif /* SLIDER_MOTOR_H */
