/* Application shell: 1 kHz tick, safety gating, arming and the debug console. */
#include "app.h"
#include "main.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "analog.h"
#include "control.h"
#include "debug_uart.h"
#include "encoder.h"
#include "imu.h"
#include "limit_switch.h"
#include "slider_motor.h"
#include "vesc_can.h"

extern TIM_HandleTypeDef htim6;
extern IWDG_HandleTypeDef hiwdg;

#define TICK_DT_S               0.001f

/* The VESC counts as silent after this long without a status frame. */
#define VESC_TIMEOUT_MS         100U

/* Ticks in a row, while armed, that a command could not be queued before I
 * decide the VESC has stopped acknowledging. */
#define VESC_TX_FAIL_TICKS      30U

/* Hard cap on the wheel current I pass on, whatever the controller asks for.
 * The VESC's own limits still apply on top. Set this for the wheel motor. */
#define WHEEL_CURRENT_LIMIT_A   20.0f

/* After a disarm I send zero current for this many ticks and then go quiet,
 * so the bus is free for VESC Tool while the robot is disarmed. */
#define DISARM_ZERO_TICKS       100U

/* Treat missing data-ready pulses on INT1 as a fault. Set to 0 to ignore
 * INT1 and rely on the SPI read check alone. */
#define IMU_DRDY_CHECK          1
#define IMU_DRDY_TIMEOUT_TICKS  20U

/* How far and how long the slider may be driven off a limit switch while
 * the input is still high. */
#define LIMIT_BACKOFF_M         0.015f
#define LIMIT_BACKOFF_TICKS     1000U

/* More overruns than this inside one second is a fault. I keep the running
 * count in 100 ms slices, so the second is really 0.9 to 1.0 s. */
#define OVERRUN_LIMIT           10U
#define OVERRUN_SLICE_MS        100U
#define OVERRUN_SLICES          10U

#define CAN_SERVICE_TICKS       100U
#define HEARTBEAT_HALF_MS       500U
#define STATUS_PERIOD_MS        1000U

/* The status line is about 385 characters with every field at full width. */
#define STATUS_LINE_LEN         512U
#define CONSOLE_LINE_LEN        16U

#define STANDARD_GRAVITY        9.80665f
#define RAD_TO_DEG              57.29578f

typedef enum {
    LIMIT_CLEAR,        /* input low, no restriction */
    LIMIT_BACKOFF,      /* input high, one direction allowed for a while */
    LIMIT_LOCKED        /* input high, both directions zeroed, fault raised */
} limit_state_t;

/* Shared with the TIM6 interrupt. Single bytes and one aligned word, and the
 * main loop takes the flag with interrupts masked. */
static volatile uint8_t tick_pending;
static volatile uint8_t tick_busy;
static volatile uint32_t overrun_count;

/* Main context only from here on. */
static sensors_t sens;
static uint32_t init_faults;
static uint32_t faults;
static uint32_t trip_faults;        /* faults that caused the last forced disarm */
static bool armed;

static bool zero_pending;           /* still owe the VESC a first zero command */
static uint32_t zero_ticks_left;
static uint32_t tx_fail_ticks;

static limit_state_t limit_state;
static int8_t limit_allowed_dir;
static int32_t limit_trip_travel;
static uint32_t limit_drive_ticks;

static uint32_t heartbeat_last_ms;
static uint32_t status_last_ms;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM6) {
        return;
    }

    /* The last tick was never picked up, or is still running. */
    if (tick_pending != 0U || tick_busy != 0U) {
        overrun_count++;
    }
    tick_pending = 1U;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == IMU_INT1_Pin) {
        imu_drdy_isr();
    }
}

static void kick_watchdog(void)
{
    (void)HAL_IWDG_Refresh(&hiwdg);
}

static float clamp_finite(float x, float limit)
{
    if (!isfinite(x)) {
        return 0.0f;
    }
    if (x > limit) {
        return limit;
    }
    if (x < -limit) {
        return -limit;
    }
    return x;
}

/* Queue the output of snprintf. If it was cut short I still end it in CRLF.
 * The buffer has to be at least three bytes. */
static void send_text(char *text, int len, uint32_t capacity)
{
    if (len <= 0) {
        return;
    }
    if ((uint32_t)len >= capacity) {
        len = (int)capacity - 1;
        text[len - 2] = '\r';
        text[len - 1] = '\n';
    }
    (void)debug_uart_write(text, (uint32_t)len);
}

static bool imu_drdy_stale(void)
{
#if IMU_DRDY_CHECK
    static uint32_t last_count;
    static uint32_t idle_ticks;
    uint32_t count = imu_drdy_count();

    if (count != last_count) {
        last_count = count;
        idle_ticks = 0U;
    } else if (idle_ticks <= IMU_DRDY_TIMEOUT_TICKS) {
        idle_ticks++;
    }
    return idle_ticks > IMU_DRDY_TIMEOUT_TICKS;
#else
    return false;
#endif
}

static bool overrun_excess(uint32_t now)
{
    static uint32_t history[OVERRUN_SLICES];
    static uint32_t idx;
    static uint32_t slice_start_ms;
    uint32_t count = overrun_count;

    if ((now - slice_start_ms) >= OVERRUN_SLICE_MS) {
        slice_start_ms = now;
        history[idx] = count;
        idx = (idx + 1U) % OVERRUN_SLICES;
    }

    /* history[idx] is now the oldest entry, the count about a second ago. */
    return (count - history[idx]) > OVERRUN_LIMIT;
}

/* Limit switch handling. When the input goes high I allow only the direction
 * opposite to the way the slider was traveling, and only for a bounded
 * back-off. The travel direction comes from the encoder with 1 mm of
 * hysteresis (see encoder.h), not from the command, because the slider can
 * be moving one way while the motor is already pushing the other. */
static void limit_track(bool pressed)
{
    int32_t moved;
    int8_t dir;

    if (!pressed) {
        limit_state = LIMIT_CLEAR;
        return;
    }

    if (limit_state == LIMIT_CLEAR) {
        dir = encoder_get_travel_direction();
        if (dir == 0) {
            /* I do not know which end this is, so nothing is safe. */
            limit_state = LIMIT_LOCKED;
        } else {
            limit_allowed_dir = (int8_t)-dir;
            limit_trip_travel = encoder_get_travel_counts();
            limit_drive_ticks = 0U;
            limit_state = LIMIT_BACKOFF;
        }
    }

    if (limit_state == LIMIT_BACKOFF) {
        /* Still high after this much travel or drive time means it is not a
         * switch I am backing off: a broken wire, or the motor and encoder
         * signs disagree. I count travel either way from the trip point. */
        moved = encoder_get_travel_counts() - limit_trip_travel;
        if (moved < 0) {
            moved = -moved;
        }
        if ((float)moved * ENCODER_M_PER_COUNT > LIMIT_BACKOFF_M ||
            limit_drive_ticks > LIMIT_BACKOFF_TICKS) {
            limit_state = LIMIT_LOCKED;
        }
    }
}

static float limit_gate(float command)
{
    if (limit_state == LIMIT_CLEAR) {
        return command;
    }
    if (limit_state == LIMIT_BACKOFF &&
        ((limit_allowed_dir > 0 && command > 0.0f) ||
         (limit_allowed_dir < 0 && command < 0.0f))) {
        limit_drive_ticks++;
        return command;
    }
    return 0.0f;
}

bool app_arm(void)
{
    if (armed) {
        return true;
    }
    /* Before the first tick nothing has looked at the live faults yet. */
    if (faults != 0U || sens.tick == 0U) {
        return false;
    }

    slider_motor_enable();
    zero_pending = false;
    zero_ticks_left = 0U;
    tx_fail_ticks = 0U;
    trip_faults = 0U;
    armed = true;
    return true;
}

void app_disarm(void)
{
    if (armed) {
        /* Whatever is still queued for the VESC is an old command now. I
         * throw it away and owe it a zero instead. */
        vesc_can_abort_tx();
        zero_pending = true;
        zero_ticks_left = 0U;
        tx_fail_ticks = 0U;
    }
    armed = false;
    slider_motor_disable();
}

bool app_is_armed(void)
{
    return armed;
}

uint32_t app_get_faults(void)
{
    return faults;
}

static void tick(void)
{
    imu_sample_t raw;
    commands_t cmd = { 0.0f, 0.0f };
    uint32_t f = init_faults;
    uint32_t now = HAL_GetTick();

    sens.tick++;
    sens.dt_s = TICK_DT_S;

    /* IMU. On a failed read the last good sample stays in place. */
    sens.imu_ok = (imu_read(&raw) == IMU_OK);
    if (sens.imu_ok) {
        imu_remap(&raw, &sens.imu);
    } else {
        f |= APP_FAULT_IMU_READ;
    }
    if (imu_drdy_stale()) {
        f |= APP_FAULT_IMU_STALE;
    }

    /* Slider. */
    encoder_update();
    sens.slider_counts = encoder_get_counts();
    sens.slider_pos_m = encoder_get_position_m();
    sens.slider_vel_mps = encoder_get_velocity_mps();

    limit_switch_update();
    sens.limit_pressed = limit_switch_is_pressed();
    limit_track(sens.limit_pressed);
    if (limit_state == LIMIT_LOCKED) {
        f |= APP_FAULT_LIMIT;
    }

    /* Analog. */
    sens.battery_v = analog_battery_v();
    sens.slider_current_a = analog_slider_current_a();
    sens.battery_low = analog_battery_low();
    if (sens.battery_low) {
        f |= APP_FAULT_BAT_LOW;
    }

    /* Wheel controller. */
    vesc_can_get_status(&sens.vesc);
    sens.vesc_ok = vesc_can_status_is_fresh(&sens.vesc, VESC_TIMEOUT_MS);
    if (!sens.vesc_ok) {
        f |= APP_FAULT_VESC_TIMEOUT;
    }
    if (tx_fail_ticks > VESC_TX_FAIL_TICKS) {
        f |= APP_FAULT_VESC_TX;
    }
    if ((sens.tick % CAN_SERVICE_TICKS) == 0U) {
        vesc_can_service();
    }

    if (overrun_excess(now)) {
        f |= APP_FAULT_OVERRUN;
    }

    /* Any fault drops the arm state. It takes a new arm command to come
     * back, so the motors never restart on their own when a fault clears. */
    faults = f;
    if (faults != 0U) {
        if (armed) {
            trip_faults = faults;
        }
        app_disarm();
    }
    sens.faults = faults;
    sens.armed = armed;

    control_step(&sens, &cmd);

    if (armed) {
        if (vesc_can_set_current(clamp_finite(cmd.wheel_current_a, WHEEL_CURRENT_LIMIT_A)) ==
            VESC_CAN_OK) {
            tx_fail_ticks = 0U;
        } else {
            tx_fail_ticks++;
        }
        slider_motor_set(limit_gate(cmd.slider_cmd));
    } else if (zero_pending) {
        /* The slider driver is already asleep. I keep trying until the VESC
         * queue takes a zero, then follow it with a short run of zeros. */
        if (vesc_can_set_current(0.0f) == VESC_CAN_OK) {
            zero_pending = false;
            zero_ticks_left = DISARM_ZERO_TICKS;
        }
    } else if (zero_ticks_left > 0U) {
        zero_ticks_left--;
        (void)vesc_can_set_current(0.0f);
    }
}

static bool take_tick(void)
{
    bool run;
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    run = (tick_pending != 0U);
    if (run) {
        tick_pending = 0U;
        tick_busy = 1U;
    }
    __set_PRIMASK(primask);

    return run;
}

static void console_command(const char *line)
{
    static const char armed_msg[] = "armed\r\n";
    static const char disarmed_msg[] = "disarmed\r\n";
    char msg[40];
    int len;

    if (strcmp(line, "arm") == 0) {
        if (app_arm()) {
            (void)debug_uart_write(armed_msg, (uint32_t)strlen(armed_msg));
        } else {
            len = snprintf(msg, sizeof(msg), "arm refused flt=0x%04lX\r\n",
                           (unsigned long)faults);
            send_text(msg, len, sizeof(msg));
        }
    } else if (strcmp(line, "disarm") == 0) {
        app_disarm();
        (void)debug_uart_write(disarmed_msg, (uint32_t)strlen(disarmed_msg));
    }
    /* Anything else is ignored. */
}

/* Commands are whole lines, "arm" or "disarm", ended by CR or LF. Upper or
 * lower case is fine. A stray character can never arm on its own. */
static void console_poll(void)
{
    static char line[CONSOLE_LINE_LEN];
    static uint32_t len;
    static bool too_long;
    uint8_t c;

    if (!debug_uart_read(&c)) {
        return;
    }

    if (c == '\r' || c == '\n') {
        if (!too_long && len > 0U) {
            line[len] = '\0';
            console_command(line);
        }
        len = 0U;
        too_long = false;
        return;
    }

    if (len >= CONSOLE_LINE_LEN - 1U) {
        too_long = true;    /* drop the whole line when it ends */
        return;
    }
    if (c >= 'A' && c <= 'Z') {
        c = (uint8_t)(c + ('a' - 'A'));
    }
    line[len] = (char)c;
    len++;
}

/* Integers only, so the small printf is enough. */
static void print_status(uint32_t now)
{
    static char line[STATUS_LINE_LEN];
    static uint32_t drdy_prev;
    uint32_t drdy = imu_drdy_count();
    long vesc_age_ms = -1L;     /* -1 = never heard from it */
    int len;

    if (sens.vesc.rx_count != 0U) {
        vesc_age_ms = (long)(now - sens.vesc.last_rx_tick);
    }

    /* trip= holds the faults behind the last forced disarm, since some of
     * them clear again faster than this line prints. */
    len = snprintf(line, sizeof(line),
                   "t=%lu arm=%u flt=0x%04lX trip=0x%04lX bat=%ldmV im=%ldmA enc=%ld lim=%u "
                   "acc=%ld,%ld,%ldmg gyr=%ld,%ld,%ldmdps tmp=%ldC drdy=%lu "
                   "vesc=%ldms erpm=%ld iw=%ldmA vin=%ldmV fet=%ldC tach=%ld "
                   "ovr=%lu candrop=%lu busoff=%lu\r\n",
                   (unsigned long)(now / 1000U),
                   (unsigned)armed,
                   (unsigned long)faults,
                   (unsigned long)trip_faults,
                   (long)(sens.battery_v * 1000.0f),
                   (long)(sens.slider_current_a * 1000.0f),
                   (long)sens.slider_counts,
                   (unsigned)sens.limit_pressed,
                   (long)(sens.imu.accel_mps2[0] * (1000.0f / STANDARD_GRAVITY)),
                   (long)(sens.imu.accel_mps2[1] * (1000.0f / STANDARD_GRAVITY)),
                   (long)(sens.imu.accel_mps2[2] * (1000.0f / STANDARD_GRAVITY)),
                   (long)(sens.imu.gyro_rps[0] * (1000.0f * RAD_TO_DEG)),
                   (long)(sens.imu.gyro_rps[1] * (1000.0f * RAD_TO_DEG)),
                   (long)(sens.imu.gyro_rps[2] * (1000.0f * RAD_TO_DEG)),
                   (long)sens.imu.temp_c,
                   (unsigned long)(drdy - drdy_prev),
                   vesc_age_ms,
                   (long)sens.vesc.erpm,
                   (long)(sens.vesc.current_a * 1000.0f),
                   (long)(sens.vesc.v_in * 1000.0f),
                   (long)sens.vesc.temp_fet_c,
                   (long)sens.vesc.tachometer,
                   (unsigned long)overrun_count,
                   (unsigned long)vesc_can_tx_dropped(),
                   (unsigned long)vesc_can_bus_off_count());
    drdy_prev = drdy;

    send_text(line, len, sizeof(line));
}

/* Runs off the HAL tick, not TIM6, so the LEDs and the status line still
 * work if the control tick never started. */
static void housekeeping(void)
{
    uint32_t now = HAL_GetTick();

    HAL_GPIO_WritePin(LED_FAULT_GPIO_Port, LED_FAULT_Pin,
                      (faults != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    if ((now - heartbeat_last_ms) >= HEARTBEAT_HALF_MS) {
        heartbeat_last_ms = now;
        HAL_GPIO_TogglePin(LED_HB_GPIO_Port, LED_HB_Pin);
    }

    if ((now - status_last_ms) >= STATUS_PERIOD_MS) {
        status_last_ms = now;
        print_status(now);
    }
}

void app_init(void)
{
    char msg[48];
    imu_status_t imu_status;
    int len;

    /* The watchdog is already running when I get here. It should stand still
     * while a debugger has the core halted, and I feed it between the slow
     * steps below. */
    __HAL_DBGMCU_FREEZE_IWDG();
    kick_watchdog();

    init_faults = 0U;
    armed = false;

    if (!analog_init()) {
        init_faults |= APP_FAULT_INIT_ADC;
    }
    kick_watchdog();

    if (!encoder_init()) {
        init_faults |= APP_FAULT_INIT_ENCODER;
    }
    if (!slider_motor_init()) {
        init_faults |= APP_FAULT_INIT_MOTOR;
    }

    /* High at boot: I cannot know which end it is, so it starts locked. */
    limit_switch_init();
    limit_state = limit_switch_is_pressed() ? LIMIT_LOCKED : LIMIT_CLEAR;
    kick_watchdog();

    imu_status = imu_init();
    if (imu_status != IMU_OK) {
        init_faults |= APP_FAULT_INIT_IMU;
    }
    kick_watchdog();

    if (vesc_can_init() != VESC_CAN_OK) {
        init_faults |= APP_FAULT_INIT_CAN;
    }

    /* After a watchdog reset the VESC may still be acting on its last
     * command, so I start by telling it zero. */
    zero_pending = true;

    /* The tick starts last so it never runs on half set up hardware. */
    if (HAL_TIM_Base_Start_IT(&htim6) != HAL_OK) {
        init_faults |= APP_FAULT_INIT_TICK;
    }
    faults = init_faults;

    /* imu= is the imu_status_t code from imu_init, 0 = fine. */
    len = snprintf(msg, sizeof(msg), "boot flt=0x%04lX imu=%d\r\n",
                   (unsigned long)init_faults, (int)imu_status);
    send_text(msg, len, sizeof(msg));
    kick_watchdog();
}

void app_run(void)
{
    debug_uart_poll();
    console_poll();

    if (take_tick()) {
        tick();
        tick_busy = 0U;

        /* Only a finished tick feeds the watchdog. If the tick stops coming
         * or never returns, the board resets within half a second. */
        kick_watchdog();
    }

    housekeeping();
}
