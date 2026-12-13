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

void tim2_init(void)
{
	// turn on the clock (APB1) for timers
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;

	// divide clock by 80 to get 1 MHz
	TIM2->PSC = 79; // 79 + 1 = 80 -> 80/80 = 1MHz

	// The period: 1Hz
	TIM2->ARR = 999999; // 999999 + 1 = 1000000 -> 1M / 1M = 1Hz

	// Update generation -> loads the values from psc and arr but does not start counter
	TIM2->EGR = TIM_EGR_UG;

	// Update interrupt
	TIM2->DIER |= TIM_DIER_UIE;
	NVIC_EnableIRQ(TIM2_IRQn);

	// counter enable
	TIM2->CR1 |= TIM_CR1_CEN;

}

void crc_init(void)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_CRCEN;
}

uint32_t crc_calc(uint32_t data)
{
	// reset CRC to initial value
	CRC->CR |= CRC_CR_RESET;

	// input new data for crc calc
	CRC->DR = data;

	// wait for 4 AHB clock cycles somehow

	return CRC->DR;

}

void TIM2_IRQHandler(void)
{
	if (TIM2->SR & TIM_SR_UIF)
	{
		TIM2->SR &= ~TIM_SR_UIF;
		GPIOA->ODR ^= (1U << 5);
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
    GPIOC->PUPDR |= (1 << 26);

    clock_init_80mhz();
    pc13_exti_init();
    tim2_init();

    while(1)
    {

    }
}
