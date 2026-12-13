/* Battery voltage and slider motor current from ADC1, plus the BAT_LOW pin. */
#include "analog.h"
#include "main.h"

#include <stdint.h>

extern ADC_HandleTypeDef hadc1;

/* Order follows the ADC sequence: IN1 (battery) then IN5 (motor current). */
#define IDX_BATTERY     0U
#define IDX_ISENSE      1U
#define NUM_CHANNELS    2U

#define COUNTS_TO_VOLTS (ANALOG_VREF_V / ANALOG_FULL_SCALE)

/* The DMA rewrites this in the background. Each entry is one aligned 16-bit
 * word, so a single read is always a whole sample. */
static volatile uint16_t samples[NUM_CHANNELS];

bool analog_init(void)
{
    if (HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED) != HAL_OK) {
        return false;
    }
    if (HAL_ADC_Start_DMA(&hadc1, (uint32_t *)samples, NUM_CHANNELS) != HAL_OK) {
        return false;
    }
    return true;
}

float analog_battery_v(void)
{
    return (float)samples[IDX_BATTERY] * COUNTS_TO_VOLTS * ANALOG_BATTERY_DIVIDER;
}

float analog_slider_current_a(void)
{
    return (float)samples[IDX_ISENSE] * COUNTS_TO_VOLTS / ANALOG_ISENSE_V_PER_A;
}

bool analog_battery_low(void)
{
    return HAL_GPIO_ReadPin(BAT_LOW_GPIO_Port, BAT_LOW_Pin) == GPIO_PIN_SET;
}
