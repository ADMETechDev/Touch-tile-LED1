#ifndef BOARD_TILE_H
#define BOARD_TILE_H

#include "tt1616_test_common.h"

/*
 * Confirm these pin assignments in EasyEDA before flashing.
 * The tile schematic shows ATtiny1616 + TTP233H-BA6 + SENS1 / M_SIG / MODE.
 */

#define UART_BAUD_REG_9600  174U

static const gpio_pin_t TILE_LED_OUT        = { PORT_ID_B, 2, false };
static const gpio_pin_t TILE_TOUCH_CHIP     = { PORT_ID_B, 5, false };
static const gpio_pin_t TILE_DIRECT_TOUCH   = { PORT_ID_A, 2, false };
static const gpio_pin_t TILE_MODE_PIN       = { PORT_ID_C, 0, false };
static const gpio_pin_t TILE_MSIG_IN        = { PORT_ID_C, 1, false };
static const gpio_pin_t TILE_MSIG_OUT       = { PORT_ID_C, 2, false };
static const gpio_pin_t TILE_STATUS_LED     = { PORT_ID_B, 1, false };

#define TILE_DIRECT_TOUCH_ADC_MUXPOS ADC_MUXPOS_AIN2_gc

#endif
