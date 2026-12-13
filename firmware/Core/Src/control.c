/* The balance controller goes here. */
#include "control.h"

void control_step(const sensors_t *in, commands_t *out)
{
    (void)in;

    out->wheel_current_a = 0.0f;
    out->slider_cmd = 0.0f;
}
