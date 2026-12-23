# Milestone 1 – Bare-Metal LED Blinky

## Objective

To configure PC13 as a GPIO output using STM32 registers and blink
the onboard blue LED at a target frequency of approximately 1 Hz.

## Hardware and tools

- STM32F401CCU6 Black Pill
- ST-LINK/V2 programmer
- Keil µVision 5

## Implementation

1. Enabled the GPIOC clock by setting GPIOCEN in RCC->AHB1ENR.
2. Cleared bits 27–26 of GPIOC->MODER, then set the field to `01`
   to configure PC13 as an output.
3. Configured PC13 as push-pull and disabled the internal pull-up
   and pull-down.
4. Used GPIOC->BSRR to drive PC13 LOW to turn the blue LED on
   and HIGH to turn it off. The LED is active-low.
5. Added a software delay after each state to create a repeating blink.

## Verification

I built and flashed the program in Keil and observed the blue LED
blinking. In Watch 1, the GPIOC clock-enable bit read `1` and the
PC13 mode field read `01`, confirming the GPIO configuration.

YouTube video link for LED blinking demonstration: https://youtu.be/Yk7J-6yaDss?is=DO3yz42pjrleaptW