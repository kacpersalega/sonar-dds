#include "stm32l476xx.h"
#include "core_cm4.h"
#include "clock.h"
#include "gpio.h"

void EXTI15_10_IRQHandler(void)
{
	if ((EXTI->PR1 & EXTI_PR1_PIF13) != 0)
	{
	    // Clear pending bit
	    EXTI->PR1 = EXTI_PR1_PIF13;

	    // Toggle PA5
	    GPIOA->ODR ^= GPIO_ODR_OD5;
	}
}

int main(void) {

	// Enable clock for GPIOA and GPIOC
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

    // Configure PA5 as output
    GPIOA->MODER &= ~GPIO_MODER_MODE5;
    GPIOA->MODER |= (1 << 10);

    // Configure PC13 as input
    GPIOC->MODER &= ~GPIO_MODER_MODE13;

    // Configure PC13 pull up resistor
    GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD13;
    GPIOC->PUPDR &= (1 << 26);

    clock_init_80mhz();
    pc13_exti_init();

    while(1)
    {

    }
}
