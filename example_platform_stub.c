#include "platform_hal.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t g_ms;
static uint16_t g_pwm;

void hal_init(void) {
    g_ms = 0;
    g_pwm = 0;
}

uint32_t hal_millis(void) {
    return g_ms;
}

bool hal_read_touch_raw(void) {
    return ((g_ms / 1000U) % 6U) == 1U;
}

bool hal_read_master_override(void) {
    return ((g_ms / 10000U) % 2U) == 1U;
}

bool hal_read_external_button(void) {
    return false;
}

uint16_t hal_read_brightness_mv(void) {
    return 500U + (uint16_t)((g_ms * 3U) % 4500U);
}

uint16_t hal_read_temperature_c(void) {
    return 35U;
}

bool hal_supply_is_stable(void) {
    return true;
}

bool hal_led_driver_feedback_ok(void) {
    return true;
}

bool hal_chain_health_ok(void) {
    return true;
}

void hal_set_led_pwm(uint16_t pwm) {
    g_pwm = pwm;
}

void hal_set_status_led(bool on) {
    (void)on;
}

void hal_set_fault_indicator(bool on) {
    if (on) {
        printf("FAULT indicator ON\n");
    }
}

void hal_log(const char *msg) {
    printf("LOG: %s\n", msg);
}

void hal_stub_advance_ms(uint32_t delta_ms) {
    g_ms += delta_ms;
}

uint16_t hal_stub_get_pwm(void) {
    return g_pwm;
}
