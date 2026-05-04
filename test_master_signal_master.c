#include "board_master.h"

int main(void) {
    gpio_make_input(MASTER_BYPASS_SW);
    gpio_make_output(MASTER_MSIG_PIN);
    gpio_make_output(MASTER_MODE_PIN);
    gpio_make_output(MASTER_LED_OUT);

    while (1) {
        bool bypass = !gpio_read(MASTER_BYPASS_SW);
        gpio_write(MASTER_MSIG_PIN, bypass);
        gpio_write(MASTER_MODE_PIN, bypass);
        gpio_write(MASTER_LED_OUT, bypass);
        tt_delay_ms(10);
    }
}
