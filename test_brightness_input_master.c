#include "board_master.h"

int main(void) {
    adc_basic_init();
    gpio_make_output(MASTER_LED_OUT);

    while (1) {
        uint16_t raw = adc_read_raw(MASTER_BRIGHTNESS_ADC_MUXPOS);
        uint8_t duty = (uint8_t)((uint32_t)raw * 100u / 1023u);
        if (duty > 100u) duty = 100u;
        soft_pwm_burst(MASTER_LED_OUT, duty, 20);
    }
}
