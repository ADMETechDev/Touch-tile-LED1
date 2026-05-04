#include "board_tile.h"

int main(void) {
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        soft_pwm_burst(TILE_LED_OUT, 100, 500);
        soft_fade_down(TILE_LED_OUT, 0, 50);
        tt_delay_ms(500);
    }
}
