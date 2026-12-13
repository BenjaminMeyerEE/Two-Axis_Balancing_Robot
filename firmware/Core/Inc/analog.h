/* Battery voltage and slider motor current from ADC1, plus the BAT_LOW pin. */
#ifndef ANALOG_H
#define ANALOG_H

#include <stdbool.h>

#define ANALOG_VREF_V               3.3f
#define ANALOG_FULL_SCALE           4095.0f     /* 16x oversampled, shifted back to 12 bits */

/* 47k over 10k divider on the battery. */
#define ANALOG_BATTERY_DIVIDER      5.7f

/* DRV8874 IPROPI current mirror into 2.7 kOhm. */
#define ANALOG_IPROPI_A_PER_A       455.0e-6f
#define ANALOG_IPROPI_OHMS          2700.0f
#define ANALOG_ISENSE_V_PER_A       (ANALOG_IPROPI_A_PER_A * ANALOG_IPROPI_OHMS)

/* Calibrate the ADC and start it converting into the DMA buffer.
 * Returns false if a HAL call failed. */
bool analog_init(void);

float analog_battery_v(void);

/* Magnitude only; IPROPI does not carry the direction. */
float analog_slider_current_a(void);

/* True while the battery comparator says the battery is low. */
bool analog_battery_low(void);

#endif /* ANALOG_H */
