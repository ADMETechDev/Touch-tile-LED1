#ifndef HARDWARE_TEST_FIRMWARE_H
#define HARDWARE_TEST_FIRMWARE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    NODE_TYPE_TILE = 0,
    NODE_TYPE_MASTER = 1
} NodeType;

typedef enum {
    FW_STATE_BOOT = 0,
    FW_STATE_SELF_TEST,
    FW_STATE_IDLE,
    FW_STATE_TOUCH_ACTIVE,
    FW_STATE_FADE_HOLD,
    FW_STATE_FADE_OUT,
    FW_STATE_MASTER_OVERRIDE,
    FW_STATE_FAULT
} FirmwareState;

typedef enum {
    TEST_NONE = 0,
    TEST_POWER_ON,
    TEST_LED_PWM,
    TEST_TOUCH,
    TEST_BRIGHTNESS,
    TEST_MASTER_OVERRIDE,
    TEST_CHAIN_HEALTH,
    TEST_SOAK
} TestMode;

typedef enum {
    FAULT_NONE = 0,
    FAULT_SUPPLY_UNSTABLE,
    FAULT_OVERTEMP,
    FAULT_LED_DRIVER,
    FAULT_TOUCH_STUCK,
    FAULT_ADC_RANGE,
    FAULT_COMM_TIMEOUT,
    FAULT_UNKNOWN
} FaultCode;

typedef struct {
    NodeType node_type;
    uint16_t pwm_max;
    uint16_t fade_hold_ms;
    uint16_t fade_out_ms;
    uint16_t touch_debounce_ms;
    uint16_t touch_release_ms;
    uint16_t self_test_led_step_ms;
    uint16_t adc_min_mv;
    uint16_t adc_max_mv;
    uint16_t overtemp_c;
    bool enable_hover_threshold;
} FirmwareConfig;

typedef struct {
    FirmwareState state;
    TestMode test_mode;
    FaultCode fault;
    bool touch_detected;
    bool master_override;
    bool external_button;
    bool supply_ok;
    bool led_driver_ok;
    bool chain_ok;
    uint16_t brightness_mv;
    uint16_t brightness_level;
    uint16_t led_pwm;
    uint16_t temperature_c;
    uint32_t uptime_ms;
    uint32_t state_time_ms;
    uint32_t last_touch_ms;
    uint32_t last_release_ms;
} FirmwareContext;

void fw_init(FirmwareContext *ctx, const FirmwareConfig *cfg);
void fw_tick_1ms(FirmwareContext *ctx, const FirmwareConfig *cfg);
void fw_run_10ms(FirmwareContext *ctx, const FirmwareConfig *cfg);
void fw_set_test_mode(FirmwareContext *ctx, TestMode mode);
const char *fw_state_name(FirmwareState state);
const char *fw_fault_name(FaultCode fault);

#endif
