#include "stm32f4xx.h"

 void delay_ms(uint32_t ms) {
 volatile uint32_t count = ms * 1600U; // ~1 ms at 16 MHz; calibrate on a scope
 while (count > 0) {
 count--;
 }
 }

  int main(void) {
    
 // 1. Enable AHB1 peripheral clock for GPIOC
 RCC->AHB1ENR |= (1U << 2);

 // 2. Clear MODER13 field (bits 27:26), then set to 01 (General Output)
 GPIOC->MODER &= ~(3U << (13 * 2));
 GPIOC->MODER |= (1U << (13 * 2));

 // 3. Configure output type as Push-Pull (OT13 = 0)
 GPIOC->OTYPER &= ~(1U << 13);

 // 4. Ensure no pull-up / pull-down (PUPDR13 = 00)
 GPIOC->PUPDR &= ~(3U << (13 * 2));

 while (1) {
 // Atomic pin control via BSRR. The LED is active-low.
 GPIOC->BSRR = (1U << (13 + 16)); // PC13 low -> LED on
 delay_ms(500);
 GPIOC->BSRR = (1U << 13); // PC13 high -> LED off
 delay_ms(500);
 }
}