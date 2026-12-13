/* Slider position from the quadrature encoder on TIM4. */
#include "encoder.h"
#include "main.h"

extern TIM_HandleTypeDef htim4;

static uint16_t last_raw;
static int32_t position;                    /* counts, sign applied */
static int32_t history[ENCODER_VEL_WINDOW]; /* position ENCODER_VEL_WINDOW..1 updates ago */
static uint32_t history_idx;
static int32_t window_delta;                /* counts moved across the window */
static int32_t travel;                      /* counts since boot, never re-zeroed */
static int32_t dir_anchor;                  /* travel value the direction is judged from */
static int8_t travel_dir;

bool encoder_init(void)
{
    if (HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL) != HAL_OK) {
        return false;
    }

    last_raw = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);
    return true;
}

void encoder_update(void)
{
    uint16_t raw = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);

    /* The 16-bit difference wraps the same way the counter does, so this is
     * right as long as the slider moves under 32768 counts between calls. */
    int16_t raw_step = (int16_t)(uint16_t)(raw - last_raw);
    int32_t step = (int32_t)ENCODER_SIGN * raw_step;
    int32_t since_anchor;

    last_raw = raw;
    position += step;
    travel += step;

    /* Direction with hysteresis. The anchor follows the slider while it keeps
     * going the same way, and the direction flips only once it has come back
     * ENCODER_DIR_MIN_COUNTS from there. */
    since_anchor = travel - dir_anchor;
    if (since_anchor >= ENCODER_DIR_MIN_COUNTS) {
        travel_dir = 1;
        dir_anchor = travel;
    } else if (since_anchor <= -ENCODER_DIR_MIN_COUNTS) {
        travel_dir = -1;
        dir_anchor = travel;
    } else if ((travel_dir > 0 && since_anchor > 0) || (travel_dir < 0 && since_anchor < 0)) {
        dir_anchor = travel;
    }

    /* The slot I am about to overwrite holds the oldest position. */
    window_delta = position - history[history_idx];
    history[history_idx] = position;
    history_idx = (history_idx + 1U) % ENCODER_VEL_WINDOW;
}

int32_t encoder_get_counts(void)
{
    return position;
}

float encoder_get_position_m(void)
{
    return (float)position * ENCODER_M_PER_COUNT;
}

float encoder_get_velocity_mps(void)
{
    /* A plain difference, no filtering. */
    return (float)window_delta * ENCODER_M_PER_COUNT *
           (ENCODER_UPDATE_HZ / (float)ENCODER_VEL_WINDOW);
}

int8_t encoder_get_travel_direction(void)
{
    return travel_dir;
}

int32_t encoder_get_travel_counts(void)
{
    return travel;
}

void encoder_set_position_m(float position_m)
{
    float counts = position_m / ENCODER_M_PER_COUNT;
    int32_t target = (int32_t)(counts >= 0.0f ? counts + 0.5f : counts - 0.5f);
    int32_t shift = target - position;

    /* I shift the history by the same amount so the velocity does not jump. */
    position = target;
    for (uint32_t i = 0U; i < ENCODER_VEL_WINDOW; i++) {
        history[i] += shift;
    }
}
