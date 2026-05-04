#include "board_master.h"

int main(void) {
    gpio_make_output(MASTER_LED_OUT);
    gpio_make_output(MASTER_STATUS_LED);

    while (1) {
        gpio_write(MASTER_LED_OUT, true);
        gpio_write(MASTER_STATUS_LED, false);
        tt_delay_ms(500);

        gpio_write(MASTER_LED_OUT, false);
        gpio_write(MASTER_STATUS_LED, true);
        tt_delay_ms(500);

        gpio_write(MASTER_LED_OUT, true);
        gpio_write(MASTER_STATUS_LED, true);
        tt_delay_ms(500);

        gpio_write(MASTER_LED_OUT, false);
        gpio_write(MASTER_STATUS_LED, false);
        tt_delay_ms(500);
    }
}
