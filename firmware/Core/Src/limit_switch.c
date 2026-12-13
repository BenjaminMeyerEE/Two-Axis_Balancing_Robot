/* Debounced slider end-of-travel switches on LIMIT_SW. */
#include "limit_switch.h"
#include "main.h"

#include <stdint.h>

static bool pressed;
static uint32_t differ_count;

/* The normally closed loop pulls the pin low. High means open. */
static bool read_pin(void)
{
    return HAL_GPIO_ReadPin(LIMIT_SW_GPIO_Port, LIMIT_SW_Pin) == GPIO_PIN_SET;
}

void limit_switch_init(void)
{
    pressed = read_pin();
    differ_count = 0U;
}

void limit_switch_update(void)
{
    uint32_t needed = pressed ? LIMIT_SWITCH_RELEASE_TICKS : LIMIT_SWITCH_PRESS_TICKS;

    if (read_pin() == pressed) {
        differ_count = 0U;
        return;
    }

    differ_count++;
    if (differ_count >= needed) {
        pressed = !pressed;
        differ_count = 0U;
    }
}

bool limit_switch_is_pressed(void)
{
    return pressed;
}
