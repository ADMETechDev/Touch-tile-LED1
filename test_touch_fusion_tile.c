#include "board_tile.h"

#define DIRECT_THRESHOLD 600

int main(void) {
    adc_basic_init();
    gpio_make_input(TILE_TOUCH_CHIP);
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        bool chip_touch = gpio_read(TILE_TOUCH_CHIP);
        uint16_t direct_raw = adc_read_raw(TILE_DIRECT_TOUCH_ADC_MUXPOS);
        bool direct_touch = (direct_raw > DIRECT_THRESHOLD);

        bool fused_touch = chip_touch || direct_touch;
        gpio_write(TILE_LED_OUT, fused_touch);
        tt_delay_ms(15);
    }
}
