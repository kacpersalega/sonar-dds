/*
 * gpio.c
 *
 *  Created on: Dec 12, 2026
 *      Author: Kacper
 */

#include "gpio.h"

void pc13_exti_init(void)
{
	// Enable clock for GPIOC
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

    // Enable clock for APB2
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Configure PC13 as input
    GPIOC->MODER &= ~GPIO_MODER_MODE13;

    // Configure PC13 pull up resistor
    GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD13;
    GPIOC->PUPDR |= (1 << 26);

    // EXTI13 on PORTC
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13;
    SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC;

    // Unmask EXTI13
    EXTI->IMR1 |= EXTI_IMR1_IM13;

    // Falling Edge interrupt detection
    EXTI->FTSR1 |= EXTI_FTSR1_FT13;

    // Clear pending bit
    EXTI->PR1 = EXTI_PR1_PIF13;

    // NVIC: EXTI13 IRQ Enable
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}
