/* Slider motor through the DRV8874 in PH/EN mode (PWM on TIM1 CH1). */
#include "slider_motor.h"
#include "main.h"

#include <math.h>
#include <stdint.h>

extern TIM_HandleTypeDef htim1;

typedef enum {
    STATE_ASLEEP,
    STATE_WAKING,
    STATE_AWAKE
} motor_state_t;

static motor_state_t state = STATE_ASLEEP;
static uint32_t wake_tick;

static void set_duty_zero(void)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0U);
}

bool slider_motor_init(void)
{
    HAL_GPIO_WritePin(MOTOR_NSLEEP_GPIO_Port, MOTOR_NSLEEP_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_DIR_GPIO_Port, MOTOR_DIR_Pin, GPIO_PIN_RESET);
    state = STATE_ASLEEP;

    set_duty_zero();
    return HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1) == HAL_OK;
}

void slider_motor_enable(void)
{
    if (state != STATE_ASLEEP) {
        return;
    }

    set_duty_zero();
    HAL_GPIO_WritePin(MOTOR_NSLEEP_GPIO_Port, MOTOR_NSLEEP_Pin, GPIO_PIN_SET);
    wake_tick = HAL_GetTick();
    state = STATE_WAKING;
}

void slider_motor_disable(void)
{
    set_duty_zero();
    HAL_GPIO_WritePin(MOTOR_NSLEEP_GPIO_Port, MOTOR_NSLEEP_Pin, GPIO_PIN_RESET);
    state = STATE_ASLEEP;
}

bool slider_motor_is_ready(void)
{
    if (state == STATE_WAKING && (HAL_GetTick() - wake_tick) >= SLIDER_MOTOR_WAKE_MS) {
        state = STATE_AWAKE;
    }
    return state == STATE_AWAKE;
}

void slider_motor_set(float command)
{
    uint32_t top;
    float magnitude;

    if (!slider_motor_is_ready()) {
        return;     /* the duty is already zero */
    }

    if (!isfinite(command)) {
        command = 0.0f;
    }
    command *= (float)SLIDER_MOTOR_SIGN;
    if (command > 1.0f) {
        command = 1.0f;
    } else if (command < -1.0f) {
        command = -1.0f;
    }

    /* PH high drives OUT1 to OUT2, PH low the other way. With zero command
     * I leave the pin where it is. */
    if (command > 0.0f) {
        HAL_GPIO_WritePin(MOTOR_DIR_GPIO_Port, MOTOR_DIR_Pin, GPIO_PIN_SET);
    } else if (command < 0.0f) {
        HAL_GPIO_WritePin(MOTOR_DIR_GPIO_Port, MOTOR_DIR_Pin, GPIO_PIN_RESET);
    }

    /* A compare value one above the period keeps the output high for the
     * whole cycle, so +-1 is a true 100 %. */
    magnitude = (command < 0.0f) ? -command : command;
    top = __HAL_TIM_GET_AUTORELOAD(&htim1) + 1U;
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint32_t)(magnitude * (float)top + 0.5f));
}
