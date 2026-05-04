#include "board_tile.h"

#define DIRECT_THRESHOLD 600

int main(void) {
    adc_basic_init();
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        uint16_t raw = adc_read_raw(TILE_DIRECT_TOUCH_ADC_MUXPOS);
        gpio_write(TILE_LED_OUT, raw > DIRECT_THRESHOLD);
        tt_delay_ms(20);
    }
}
