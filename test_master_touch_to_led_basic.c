#include "board_master.h"

int main(void) {
    gpio_make_input(MASTER_TOUCH_CHIP);
    gpio_make_output(MASTER_LED_OUT);

    while (1) {
        bool touched = gpio_read(MASTER_TOUCH_CHIP);
        if (touched) {
            gpio_write(MASTER_LED_OUT, true);
        } else {
            soft_fade_down(MASTER_LED_OUT, 0, 20);
        }
        tt_delay_ms(10);
    }
}
