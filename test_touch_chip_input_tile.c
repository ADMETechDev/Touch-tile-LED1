#include "board_tile.h"

int main(void) {
    gpio_make_output(TILE_LED_OUT);
    gpio_make_input(TILE_TOUCH_CHIP);

    while (1) {
        bool touched = gpio_read(TILE_TOUCH_CHIP);
        gpio_write(TILE_LED_OUT, touched);
        tt_delay_ms(10);
    }
}
