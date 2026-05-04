#ifndef BOARD_MASTER_H
#define BOARD_MASTER_H

#include "tt1616_test_common.h"

/*
 * Confirm these pin assignments in EasyEDA before flashing.
 * The master schematic shows ATtiny1616 + TTP233H-BA6 + POT / SW / M_SIG / MODE.
 */

#define UART_BAUD_REG_9600  174U

static const gpio_pin_t MASTER_LED_OUT      = { PORT_ID_B, 1, false };
static const gpio_pin_t MASTER_TOUCH_CHIP   = { PORT_ID_B, 5, false };
static const gpio_pin_t MASTER_DIRECT_TOUCH  = { PORT_ID_A, 2, false };
static const gpio_pin_t MASTER_BYPASS_SW    = { PORT_ID_B, 3, true  };
static const gpio_pin_t MASTER_EXT_BUTTON   = { PORT_ID_C, 0, true  };
static const gpio_pin_t MASTER_MODE_PIN     = { PORT_ID_C, 1, false };
static const gpio_pin_t MASTER_MSIG_PIN     = { PORT_ID_C, 2, false };
static const gpio_pin_t MASTER_STATUS_LED   = { PORT_ID_B, 2, false };

#define MASTER_BRIGHTNESS_ADC_MUXPOS ADC_MUXPOS_AIN7_gc
#define MASTER_DIRECT_TOUCH_ADC_MUXPOS ADC_MUXPOS_AIN2_gc

#endif
