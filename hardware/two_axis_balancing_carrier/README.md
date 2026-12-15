# Carrier board rev 1 (superseded)

This is the first carrier board, built around a Nucleo-G474RE. It has been replaced by
rev 2 in `../two_axis_balancing_carrier_mcu_version/`, which puts a bare STM32G474RET6
directly on the board.

It is kept for reference only and will not be built. It does not work with the current
power board. Its 2×5 ribbon is still wired for the old TB6612FNG driver (`STBY`, `AIN1`,
`AIN2`, `PWMA`), while the power board now uses a DRV8874 (`MOTOR_NSLEEP`, `MOTOR_DIR`,
`MOTOR_PWM`, `MOTOR_ISENSE`).
