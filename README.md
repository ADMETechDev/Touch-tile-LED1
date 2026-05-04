# ATtiny1616 Basic Hardware Test Codes

This package is a very basic, one-file-per-test set for the Touch Tile project.

According to the uploaded schematics, both boards use:
- ATtiny1616
- TTP233H-BA6 touch sensor

Boards:
- Master Controller PCB
- LED Tile PCB

## Build example

avr-gcc -mmcu=attiny1616 -DF_CPU=5000000UL -Os \
  tt1616_test_common.c test_led_output_tile.c \
  -o test_led_output_tile.elf

avr-objcopy -O ihex -R .eeprom test_led_output_tile.elf test_led_output_tile.hex
