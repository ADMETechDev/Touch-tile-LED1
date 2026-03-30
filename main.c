#include "hardware_test_firmware.h"
#include "platform_hal.h"

#include <stdio.h>

void hal_stub_advance_ms(uint32_t delta_ms);
uint16_t hal_stub_get_pwm(void);

int main(void) {
    FirmwareConfig cfg = {
        .node_type = NODE_TYPE_TILE,
        .pwm_max = 65535,
        .fade_hold_ms = 600,
        .fade_out_ms = 1200,
        .touch_debounce_ms = 40,
        .touch_release_ms = 50,
        .self_test_led_step_ms = 200,
        .adc_min_mv = 0,
        .adc_max_mv = 5000,
        .overtemp_c = 85,
        .enable_hover_threshold = false,
    };

    FirmwareContext ctx;
    hal_init();
    fw_init(&ctx, &cfg);

    for (int i = 0; i < 500; ++i) {
        fw_tick_1ms(&ctx, &cfg);
        hal_stub_advance_ms(1);
        if ((i % 10) == 0) {
            fw_run_10ms(&ctx, &cfg);
            printf("t=%lu state=%s pwm=%u brightness=%u fault=%s\n",
                (unsigned long)ctx.uptime_ms,
                fw_state_name(ctx.state),
                hal_stub_get_pwm(),
                ctx.brightness_level,
                fw_fault_name(ctx.fault));
        }
    }

    return 0;
}
