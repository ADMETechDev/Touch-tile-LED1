#include "hardware_test_firmware.h"
#include "platform_hal.h"

#include <stdio.h>
#include <string.h>

static uint16_t clamp_u16(uint16_t value, uint16_t min_v, uint16_t max_v) {
    if (value < min_v) return min_v;
    if (value > max_v) return max_v;
    return value;
}

static uint16_t map_brightness_mv(const FirmwareConfig *cfg, uint16_t mv) {
    uint16_t clamped = clamp_u16(mv, cfg->adc_min_mv, cfg->adc_max_mv);
    uint32_t span = (uint32_t)(cfg->adc_max_mv - cfg->adc_min_mv);
    uint32_t shifted = (uint32_t)(clamped - cfg->adc_min_mv);
    if (span == 0U) return 0;
    return (uint16_t)((shifted * cfg->pwm_max) / span);
}

static void enter_fault(FirmwareContext *ctx, FaultCode code) {
    ctx->fault = code;
    ctx->state = FW_STATE_FAULT;
    ctx->state_time_ms = 0;
    ctx->led_pwm = 0;
    hal_set_led_pwm(0);
    hal_set_fault_indicator(true);
}

static void refresh_inputs(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    (void)cfg;
    ctx->touch_detected = hal_read_touch_raw();
    ctx->master_override = hal_read_master_override();
    ctx->external_button = hal_read_external_button();
    ctx->brightness_mv = hal_read_brightness_mv();
    ctx->brightness_level = map_brightness_mv(cfg, ctx->brightness_mv);
    ctx->temperature_c = hal_read_temperature_c();
    ctx->supply_ok = hal_supply_is_stable();
    ctx->led_driver_ok = hal_led_driver_feedback_ok();
    ctx->chain_ok = hal_chain_health_ok();
}

static void apply_output(FirmwareContext *ctx) {
    hal_set_led_pwm(ctx->led_pwm);
    hal_set_status_led(ctx->state != FW_STATE_FAULT);
}

static void handle_common_faults(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    if (!ctx->supply_ok) {
        enter_fault(ctx, FAULT_SUPPLY_UNSTABLE);
        return;
    }
    if (!ctx->led_driver_ok) {
        enter_fault(ctx, FAULT_LED_DRIVER);
        return;
    }
    if (ctx->temperature_c >= cfg->overtemp_c) {
        enter_fault(ctx, FAULT_OVERTEMP);
        return;
    }
    if (ctx->brightness_mv < cfg->adc_min_mv || ctx->brightness_mv > cfg->adc_max_mv) {
        enter_fault(ctx, FAULT_ADC_RANGE);
        return;
    }
}

static void run_self_test(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    uint32_t step = ctx->state_time_ms / cfg->self_test_led_step_ms;
    switch (step) {
        case 0: ctx->led_pwm = 0; break;
        case 1: ctx->led_pwm = cfg->pwm_max / 4U; break;
        case 2: ctx->led_pwm = cfg->pwm_max / 2U; break;
        case 3: ctx->led_pwm = (cfg->pwm_max * 3U) / 4U; break;
        case 4: ctx->led_pwm = cfg->pwm_max; break;
        default:
            ctx->led_pwm = 0;
            ctx->state = FW_STATE_IDLE;
            ctx->state_time_ms = 0;
            return;
    }
}

static void run_test_mode(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    switch (ctx->test_mode) {
        case TEST_NONE:
            return;
        case TEST_POWER_ON:
            ctx->state = FW_STATE_SELF_TEST;
            run_self_test(ctx, cfg);
            return;
        case TEST_LED_PWM:
            ctx->led_pwm = (uint16_t)((ctx->uptime_ms * 8U) % (cfg->pwm_max + 1U));
            return;
        case TEST_TOUCH:
            ctx->led_pwm = ctx->touch_detected ? cfg->pwm_max : 0;
            return;
        case TEST_BRIGHTNESS:
            ctx->led_pwm = ctx->brightness_level;
            return;
        case TEST_MASTER_OVERRIDE:
            ctx->led_pwm = ctx->master_override ? cfg->pwm_max : 0;
            return;
        case TEST_CHAIN_HEALTH:
            ctx->led_pwm = ctx->chain_ok ? cfg->pwm_max / 3U : 0;
            if (!ctx->chain_ok) {
                enter_fault(ctx, FAULT_COMM_TIMEOUT);
            }
            return;
        case TEST_SOAK:
            ctx->led_pwm = (ctx->touch_detected || ctx->master_override) ? ctx->brightness_level : (cfg->pwm_max / 8U);
            return;
        default:
            return;
    }
}

void fw_init(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->state = FW_STATE_BOOT;
    ctx->test_mode = TEST_POWER_ON;
    ctx->supply_ok = true;
    ctx->led_driver_ok = true;
    ctx->chain_ok = true;
    ctx->brightness_mv = cfg->adc_min_mv;
}

void fw_tick_1ms(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    (void)cfg;
    ctx->uptime_ms++;
    ctx->state_time_ms++;
}

void fw_run_10ms(FirmwareContext *ctx, const FirmwareConfig *cfg) {
    refresh_inputs(ctx, cfg);
    handle_common_faults(ctx, cfg);
    if (ctx->state == FW_STATE_FAULT) {
        apply_output(ctx);
        return;
    }

    if (ctx->test_mode != TEST_NONE) {
        run_test_mode(ctx, cfg);
        apply_output(ctx);
        return;
    }

    if (ctx->master_override) {
        ctx->state = FW_STATE_MASTER_OVERRIDE;
        ctx->led_pwm = ctx->brightness_level;
        apply_output(ctx);
        return;
    }

    switch (ctx->state) {
        case FW_STATE_BOOT:
            ctx->state = FW_STATE_SELF_TEST;
            ctx->state_time_ms = 0;
            break;

        case FW_STATE_SELF_TEST:
            run_self_test(ctx, cfg);
            break;

        case FW_STATE_IDLE:
            ctx->led_pwm = 0;
            if (ctx->touch_detected) {
                ctx->state = FW_STATE_TOUCH_ACTIVE;
                ctx->state_time_ms = 0;
                ctx->last_touch_ms = ctx->uptime_ms;
            }
            break;

        case FW_STATE_TOUCH_ACTIVE:
            ctx->led_pwm = ctx->brightness_level;
            if (!ctx->touch_detected) {
                ctx->state = FW_STATE_FADE_HOLD;
                ctx->state_time_ms = 0;
                ctx->last_release_ms = ctx->uptime_ms;
            }
            break;

        case FW_STATE_FADE_HOLD:
            ctx->led_pwm = ctx->brightness_level;
            if (ctx->touch_detected) {
                ctx->state = FW_STATE_TOUCH_ACTIVE;
                ctx->state_time_ms = 0;
            } else if (ctx->state_time_ms >= cfg->fade_hold_ms) {
                ctx->state = FW_STATE_FADE_OUT;
                ctx->state_time_ms = 0;
            }
            break;

        case FW_STATE_FADE_OUT:
            if (ctx->touch_detected) {
                ctx->state = FW_STATE_TOUCH_ACTIVE;
                ctx->state_time_ms = 0;
                ctx->led_pwm = ctx->brightness_level;
            } else {
                uint32_t remaining = (ctx->state_time_ms >= cfg->fade_out_ms)
                    ? 0U
                    : (uint32_t)(cfg->fade_out_ms - ctx->state_time_ms);
                ctx->led_pwm = (uint16_t)((remaining * ctx->brightness_level) / cfg->fade_out_ms);
                if (ctx->state_time_ms >= cfg->fade_out_ms) {
                    ctx->state = FW_STATE_IDLE;
                    ctx->state_time_ms = 0;
                    ctx->led_pwm = 0;
                }
            }
            break;

        case FW_STATE_MASTER_OVERRIDE:
            ctx->led_pwm = ctx->brightness_level;
            if (!ctx->master_override) {
                ctx->state = FW_STATE_IDLE;
                ctx->state_time_ms = 0;
            }
            break;

        case FW_STATE_FAULT:
        default:
            enter_fault(ctx, FAULT_UNKNOWN);
            break;
    }

    apply_output(ctx);
}

void fw_set_test_mode(FirmwareContext *ctx, TestMode mode) {
    ctx->test_mode = mode;
    ctx->state_time_ms = 0;
}

const char *fw_state_name(FirmwareState state) {
    switch (state) {
        case FW_STATE_BOOT: return "BOOT";
        case FW_STATE_SELF_TEST: return "SELF_TEST";
        case FW_STATE_IDLE: return "IDLE";
        case FW_STATE_TOUCH_ACTIVE: return "TOUCH_ACTIVE";
        case FW_STATE_FADE_HOLD: return "FADE_HOLD";
        case FW_STATE_FADE_OUT: return "FADE_OUT";
        case FW_STATE_MASTER_OVERRIDE: return "MASTER_OVERRIDE";
        case FW_STATE_FAULT: return "FAULT";
        default: return "UNKNOWN";
    }
}

const char *fw_fault_name(FaultCode fault) {
    switch (fault) {
        case FAULT_NONE: return "NONE";
        case FAULT_SUPPLY_UNSTABLE: return "SUPPLY_UNSTABLE";
        case FAULT_OVERTEMP: return "OVERTEMP";
        case FAULT_LED_DRIVER: return "LED_DRIVER";
        case FAULT_TOUCH_STUCK: return "TOUCH_STUCK";
        case FAULT_ADC_RANGE: return "ADC_RANGE";
        case FAULT_COMM_TIMEOUT: return "CHAIN_TIMEOUT";
        case FAULT_UNKNOWN: return "UNKNOWN";
        default: return "UNKNOWN";
    }
}
