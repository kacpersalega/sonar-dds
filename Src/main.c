#include "stm32l476xx.h"
#include "core_cm4.h"

// this function initializes HCLK and peripherial buses to 80MHz
void initialize_clock(void)
{
	// Enable 4 wait cycles according to datasheet (because 80MHz clock will be used)
	FLASH->ACR &= ~FLASH_ACR_LATENCY;
	FLASH->ACR |= FLASH_ACR_LATENCY_4WS;

	// Makes cpu faster
	FLASH->ACR &= ~FLASH_ACR_PRFTEN;
	FLASH->ACR |= FLASH_ACR_PRFTEN;

	// Enables sourcing clk signal from HSI oscillator
	RCC->CR &= ~RCC_CR_HSION;
	RCC->CR |= RCC_CR_HSION;

	// Wait until HSI stabilizes
	while ((RCC->CR & RCC_CR_HSIRDY) == 0)
	{

	}


	// Wait until PLL is turned off
	RCC->CR &= ~RCC_CR_PLLON;
	while ((RCC->CR & RCC_CR_PLLRDY) != 0)
	{

	}

	// Enable HSI as PLL source
	RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLSRC_HSI;
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSI;

	// PLLM = 1 (input divider)
	RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLM;

	// PLLN = X 10 (VCO multiplier)
	RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLN;
	RCC->PLLCFGR |= (10U << RCC_PLLCFGR_PLLN_Pos);

	// PLLR = 2 (output divider)
	RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLR;

	// PLLEN
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLREN;

	// Turn back PLL on
	RCC->CR |= RCC_CR_PLLON;
	while ((RCC->CR & RCC_CR_PLLRDY) == 0)
	{

	}

	// Set PLL as main CLK source
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW;

	// Wait until setting PLL as main CLK source finishes
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
	{

	}

	SystemCoreClockUpdate();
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

    while (1)
    {
    	if ((GPIOC->IDR & (1 << 13)) == 0)
    	{
    		GPIOA->ODR |= (1 << 5);
    	}
    	else
    	{
    		GPIOA->ODR &= ~(1 << 5);
    	}
    }
}
