/* Application shell: 1 kHz tick, safety gating, arming and the debug console. */
#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stdint.h>

/* Fault bits, shown as flt= on the status line. The init faults stay set
 * until reset; the others follow the live condition. Any fault disarms. */
#define APP_FAULT_INIT_IMU      0x0001U     /* IMU did not answer or configure */
#define APP_FAULT_INIT_CAN      0x0002U     /* FDCAN did not start */
#define APP_FAULT_INIT_ENCODER  0x0004U     /* TIM4 did not start */
#define APP_FAULT_INIT_MOTOR    0x0008U     /* TIM1 PWM did not start */
#define APP_FAULT_INIT_ADC      0x0010U     /* ADC calibration or DMA start failed */
#define APP_FAULT_INIT_TICK     0x0020U     /* TIM6 did not start */
#define APP_FAULT_BAT_LOW       0x0100U     /* battery comparator tripped */
#define APP_FAULT_IMU_READ      0x0200U     /* IMU read failed this tick */
#define APP_FAULT_IMU_STALE     0x0400U     /* no data-ready pulses from the IMU */
#define APP_FAULT_VESC_TIMEOUT  0x0800U     /* no VESC status frame recently */
#define APP_FAULT_VESC_TX       0x1000U     /* VESC is not acknowledging commands */
#define APP_FAULT_LIMIT         0x2000U     /* limit input high with no safe way to back off */
#define APP_FAULT_OVERRUN       0x4000U     /* too many tick overruns in one second */

/* Call once from main after the MX_ init calls. */
void app_init(void);

/* Call from the main loop on every pass. */
void app_run(void);

/* Arm the outputs. Refused (returns false) while any fault is active.
 * Call from main context only. */
bool app_arm(void);

/* Zero the outputs and put the slider driver to sleep. */
void app_disarm(void);

bool app_is_armed(void);
uint32_t app_get_faults(void);

#endif /* APP_H */
