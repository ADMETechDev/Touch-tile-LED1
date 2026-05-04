#include "board_tile.h"

int main(void) {
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        led_flash(TILE_LED_OUT, 1, 150, 150);
        led_flash(TILE_LED_OUT, 1, 300, 150);
        led_flash(TILE_LED_OUT, 1, 600, 300);
        tt_delay_ms(1000);
    }
}
