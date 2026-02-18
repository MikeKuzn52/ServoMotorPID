#include "stm32f103xb.h"

uint32_t SystemCoreClock = 72000000;

void SystemInit(void) {
	/* Enable HSE */
	RCC->CR |= RCC_CR_HSEON;
	while(!(RCC->CR & RCC_CR_HSERDY)) {}

	/* Flash: 2 wait states + prefetch */
	FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_1;
	FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

	/* AHB=72MHz, APB1=36MHz, APB2=72MHz */
	RCC->CFGR = 0;
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
	RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;
	RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

	/* PLL source = HSE, mul = x9 => 8MHz*9=72MHz */
	RCC->CFGR |= RCC_CFGR_PLLSRC;
	RCC->CFGR |= RCC_CFGR_PLLMULL9;

	/* Enable PLL */
	RCC->CR |= RCC_CR_PLLON;
	while(!(RCC->CR & RCC_CR_PLLRDY)) {}

	/* Switch SYSCLK to PLL */
	RCC->CFGR |= RCC_CFGR_SW_PLL;
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {}

	SystemCoreClock = 72000000;
}

void SystemCoreClockUpdate(void) {
	SystemCoreClock = 72000000;
}
