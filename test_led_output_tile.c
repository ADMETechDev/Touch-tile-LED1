#include "board_tile.h"

int main(void) {
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        gpio_write(TILE_LED_OUT, false); tt_delay_ms(1000);
        soft_pwm_burst(TILE_LED_OUT, 20, 800);
        soft_pwm_burst(TILE_LED_OUT, 50, 800);
        soft_pwm_burst(TILE_LED_OUT, 100, 800);
        gpio_write(TILE_LED_OUT, false); tt_delay_ms(800);
    }
}
