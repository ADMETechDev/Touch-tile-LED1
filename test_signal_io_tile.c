#include "board_tile.h"

int main(void) {
    gpio_make_input(TILE_MODE_PIN);
    gpio_make_input(TILE_MSIG_IN);
    gpio_make_output(TILE_MSIG_OUT);
    gpio_make_output(TILE_LED_OUT);

    while (1) {
        bool mode = gpio_read(TILE_MODE_PIN);
        bool msig = gpio_read(TILE_MSIG_IN);

        gpio_write(TILE_MSIG_OUT, msig);
        gpio_write(TILE_LED_OUT, mode || msig);
        tt_delay_ms(10);
    }
}
