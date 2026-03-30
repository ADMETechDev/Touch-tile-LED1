#ifndef PLATFORM_HAL_H
#define PLATFORM_HAL_H

#include <stdbool.h>
#include <stdint.h>

void hal_init(void);
uint32_t hal_millis(void);

bool hal_read_touch_raw(void);
bool hal_read_master_override(void);
bool hal_read_external_button(void);
uint16_t hal_read_brightness_mv(void);
uint16_t hal_read_temperature_c(void);

bool hal_supply_is_stable(void);
bool hal_led_driver_feedback_ok(void);
bool hal_chain_health_ok(void);

void hal_set_led_pwm(uint16_t pwm);
void hal_set_status_led(bool on);
void hal_set_fault_indicator(bool on);
void hal_log(const char *msg);

#endif
