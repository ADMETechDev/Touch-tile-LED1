#include "board_master.h"

int main(void) {
    gpio_make_input(MASTER_EXT_BUTTON);
    gpio_make_output(MASTER_STATUS_LED);

    while (1) {
        bool pressed = !gpio_read(MASTER_EXT_BUTTON);
        gpio_write(MASTER_STATUS_LED, pressed);
        tt_delay_ms(10);
    }
}
