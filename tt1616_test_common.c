#include "tt1616_test_common.h"
#include <util/delay.h>

static inline PORT_t* port_ptr(port_id_t id) {
    switch (id) {
        case PORT_ID_A: return &PORTA;
        case PORT_ID_B: return &PORTB;
        default:        return &PORTC;
    }
}

static inline VPORT_t* vport_ptr(port_id_t id) {
    switch (id) {
        case PORT_ID_A: return &VPORTA;
        case PORT_ID_B: return &VPORTB;
        default:        return &VPORTC;
    }
}

void tt_delay_ms(uint16_t ms) {
    while (ms--) {
        _delay_ms(1);
    }
}

void gpio_make_output(gpio_pin_t pin) {
    VPORT_t *vp = vport_ptr(pin.port);
    vp->DIR |= (uint8_t)(1u << pin.bit);
}

void gpio_make_input(gpio_pin_t pin) {
    PORT_t *p = port_ptr(pin.port);
    VPORT_t *vp = vport_ptr(pin.port);
    vp->DIR &= (uint8_t)~(1u << pin.bit);
    if (pin.pullup) {
        (&p->PIN0CTRL)[pin.bit] |= PORT_PULLUPEN_bm;
    } else {
        (&p->PIN0CTRL)[pin.bit] &= (uint8_t)~PORT_PULLUPEN_bm;
    }
}

void gpio_write(gpio_pin_t pin, bool high) {
    VPORT_t *vp = vport_ptr(pin.port);
    if (high) {
        vp->OUT |= (uint8_t)(1u << pin.bit);
    } else {
        vp->OUT &= (uint8_t)~(1u << pin.bit);
    }
}

void gpio_toggle(gpio_pin_t pin) {
    VPORT_t *vp = vport_ptr(pin.port);
    vp->OUT ^= (uint8_t)(1u << pin.bit);
}

bool gpio_read(gpio_pin_t pin) {
    VPORT_t *vp = vport_ptr(pin.port);
    return (vp->IN & (uint8_t)(1u << pin.bit)) != 0;
}

void adc_basic_init(void) {
    VREF.ADC0REF = VREF_REFSEL_VDD_gc;
    ADC0.CTRLC = ADC_REFSEL_VDDREF_gc | ADC_PRESC_DIV16_gc;
    ADC0.CTRLA = ADC_ENABLE_bm;
}

uint16_t adc_read_raw(uint8_t muxpos_gc) {
    ADC0.MUXPOS = muxpos_gc;
    ADC0.COMMAND = ADC_STCONV_bm;
    while ((ADC0.INTFLAGS & ADC_RESRDY_bm) == 0) {
    }
    ADC0.INTFLAGS = ADC_RESRDY_bm;
    return ADC0.RES;
}

void uart0_basic_init(uint16_t baud_reg) {
    USART0.BAUD = baud_reg;
    USART0.CTRLB = USART_TXEN_bm;
}

void uart0_putc(char c) {
    while (!(USART0.STATUS & USART_DREIF_bm)) {
    }
    USART0.TXDATAL = c;
}

void uart0_print(const char *s) {
    while (*s) {
        uart0_putc(*s++);
    }
}

void uart0_print_u16(uint16_t v) {
    char buf[6];
    uint8_t i = 0;
    if (v == 0) {
        uart0_putc('0');
        return;
    }
    while (v > 0 && i < sizeof(buf)) {
        buf[i++] = (char)('0' + (v % 10u));
        v /= 10u;
    }
    while (i > 0) {
        uart0_putc(buf[--i]);
    }
}

void uart0_print_u32(uint32_t v) {
    char buf[11];
    uint8_t i = 0;
    if (v == 0) {
        uart0_putc('0');
        return;
    }
    while (v > 0 && i < sizeof(buf)) {
        buf[i++] = (char)('0' + (v % 10u));
        v /= 10u;
    }
    while (i > 0) {
        uart0_putc(buf[--i]);
    }
}

void uart0_println(const char *s) {
    uart0_print(s);
    uart0_print("\r\n");
}

void led_flash(gpio_pin_t led_pin, uint8_t times, uint16_t on_ms, uint16_t off_ms) {
    for (uint8_t i = 0; i < times; i++) {
        gpio_write(led_pin, true);
        tt_delay_ms(on_ms);
        gpio_write(led_pin, false);
        tt_delay_ms(off_ms);
    }
}

void soft_pwm_burst(gpio_pin_t led_pin, uint8_t duty_percent, uint16_t duration_ms) {
    uint16_t slices = duration_ms * 10u;
    uint8_t on_ticks = duty_percent;
    uint8_t off_ticks = 100u - duty_percent;

    while (slices--) {
        for (uint8_t i = 0; i < on_ticks; i++) {
            gpio_write(led_pin, true);
            _delay_us(10);
        }
        for (uint8_t i = 0; i < off_ticks; i++) {
            gpio_write(led_pin, false);
            _delay_us(10);
        }
    }
}

void soft_fade_down(gpio_pin_t led_pin, uint16_t top_ms, uint16_t step_ms) {
    (void)top_ms;
    for (int duty = 100; duty >= 0; duty -= 5) {
        soft_pwm_burst(led_pin, (uint8_t)duty, step_ms);
    }
    gpio_write(led_pin, false);
}
