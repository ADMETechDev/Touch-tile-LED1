#include "board_tile.h"

int main(void) {
    gpio_make_output(TILE_LED_OUT);
    gpio_make_input(TILE_DIRECT_TOUCH);

    while (1) {
        bool touched = gpio_read(TILE_DIRECT_TOUCH);
        gpio_write(TILE_LED_OUT, touched);
        tt_delay_ms(10);
    }
}
