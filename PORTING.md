# Porting notes

## Recommended target mapping for ATtiny1616

This package is written as portable C. For ATtiny1616 integration, map the HAL functions to:

- touch input: TTP223 digital output input pin
- master override: mode line or bypass line input
- external button: dedicated GPIO on master board
- brightness input: ADC channel reading the distributed 0 to 5 V dimming line through a safe divider if required by the MCU
- temperature: onboard or optional thermistor channel if present
- LED PWM: TCA or TCB timer output driving the AO3400A gate stage
- diagnostic indicators: spare LED or UART logging if available

## Implementation guidance

1. initialize GPIOs in a safe state before enabling PWM
2. enable brownout where supported
3. start ADC only after reference is stable
4. debounce TTP223 input in firmware even though the device is digital
5. sample brightness periodically and low pass filter it to reject noise on long chains
6. keep master override priority above all local tile states
7. when a critical fault is detected, force PWM off and expose the fault through the diagnostic output
8. for hardware test builds, allow selecting test mode using compile time defines or a pin strap

## Recommended hardware test cases

- power ramp test
- brownout recovery test
- touch through wood thickness tolerance test
- analog dimming sweep from 0 V to 5 V
- LED full scale thermal soak
- master bypass noise immunity over long cable
- chain consistency across the maximum intended tile count
