/*
 * clock.c
 *
 *  Created on: Dec 12, 2026
 *      Author: Kacper
 */

#include "clock.h"

// this function initializes HCLK and peripheral buses to 80MHz
void clock_init_80mhz(void)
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
	while ((RCC->CR & RCC_CR_HSIRDY) == 0);


	// Wait until PLL is turned off
	RCC->CR &= ~RCC_CR_PLLON;
	while ((RCC->CR & RCC_CR_PLLRDY) != 0);

	// Enable HSI as PLL source
	RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLSRC;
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
	while ((RCC->CR & RCC_CR_PLLRDY) == 0);

	// Set PLL as main CLK source
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW;

	// Wait until setting PLL as main CLK source finishes
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

}
