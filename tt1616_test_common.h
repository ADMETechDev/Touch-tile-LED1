#ifndef TT1616_TEST_COMMON_H
#define TT1616_TEST_COMMON_H

#ifndef F_CPU
#define F_CPU 5000000UL
#endif

#include <avr/io.h>
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PORT_ID_A = 0,
    PORT_ID_B,
    PORT_ID_C
} port_id_t;

typedef struct {
    port_id_t port;
    uint8_t bit;
    bool pullup;
} gpio_pin_t;

void tt_delay_ms(uint16_t ms);

void gpio_make_output(gpio_pin_t pin);
void gpio_make_input(gpio_pin_t pin);
void gpio_write(gpio_pin_t pin, bool high);
void gpio_toggle(gpio_pin_t pin);
bool gpio_read(gpio_pin_t pin);

void adc_basic_init(void);
uint16_t adc_read_raw(uint8_t muxpos_gc);

void uart0_basic_init(uint16_t baud_reg);
void uart0_putc(char c);
void uart0_print(const char *s);
void uart0_print_u16(uint16_t v);
void uart0_print_u32(uint32_t v);
void uart0_println(const char *s);

void led_flash(gpio_pin_t led_pin, uint8_t times, uint16_t on_ms, uint16_t off_ms);
void soft_pwm_burst(gpio_pin_t led_pin, uint8_t duty_percent, uint16_t duration_ms);
void soft_fade_down(gpio_pin_t led_pin, uint16_t top_ms, uint16_t step_ms);

#endif
