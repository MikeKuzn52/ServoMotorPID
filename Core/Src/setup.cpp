#include "stm32f103xb.h"
#include "setup.h"

void (*Setup::motor1Callback)(bool, bool) = {};
void (*Setup::timer10ms)() = {};

void setupPin() {
	/*
	 * 01 → 10 MHz
	 * 10 → 2 MHz
	 * 11 → 50 MHz (max power)
	*/
	// PortA & PortB & PortC set power ENABLE
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;
	// set PinC13 as PIO output
	GPIOC->CRH &= ~(GPIO_CRH_MODE13 | GPIO_CRH_CNF13);
	GPIOC->CRH |= GPIO_CRH_MODE13_0;
	// set PinA12 as PIO output
	GPIOA->CRH &= ~(GPIO_CRH_MODE12 | GPIO_CRH_CNF12);
	GPIOA->CRH |= GPIO_CRH_MODE12_0;
	// set PinA10 as PIO output
	GPIOA->CRH &= ~(GPIO_CRH_MODE10 | GPIO_CRH_CNF10);
	GPIOA->CRH |= GPIO_CRH_MODE10_0;

	// Очистить настройки PB10, PB11
	GPIOB->CRH &= ~(GPIO_CRH_MODE10 | GPIO_CRH_CNF10 | GPIO_CRH_MODE11 | GPIO_CRH_CNF11);
	// MODE=00 (input), CNF=10 (input pull-up/down)
	GPIOB->CRH |=  (GPIO_CRH_CNF10_1 | GPIO_CRH_CNF11_1);
	// Подтяжка к 1 (pull-up)
	GPIOB->ODR |= (1<<10) | (1<<11);
}

void setupPWMandTimer() {
	// Set PA11 as PWM on TIM1
	// PortA & TIM1 set power ENABLE
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_TIM1EN;
	// PA11: TIM push-pull 2 MHz
	GPIOA->CRH &= ~(GPIO_CRH_MODE11 | GPIO_CRH_CNF11);
	GPIOA->CRH |=  (GPIO_CRH_MODE11_1 | GPIO_CRH_CNF11_1);
	// TIM1: PSC+ARR
	TIM1->PSC = 0;		  // 72 MHz timer
	TIM1->ARR = 3600-1;	 // 20 kHz PWM
	TIM1->RCR = 200-1;	  // update IRQ @ 100Hz (каждые 200 периодов)
	TIM1->CCR4 = 0;		 // 500 - 50%
	// PWM mode 1 on CH4 + enable
	TIM1->CCMR2 &= ~TIM_CCMR2_OC4M;
	TIM1->CCMR2 |=  (6 << TIM_CCMR2_OC4M_Pos) | TIM_CCMR2_OC4PE;
	TIM1->CCER  |=  TIM_CCER_CC4E;
	// advanced timer outputs
	TIM1->BDTR |= TIM_BDTR_MOE;
	// interrupt enable
	TIM1->DIER |= TIM_DIER_UIE;   
	NVIC_EnableIRQ(TIM1_UP_IRQn);
	// enable
	TIM1->CR1 |= TIM_CR1_ARPE | TIM_CR1_CEN;
}

void setupInterupt() {
	RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
	// Привязать PB10 к EXTI10
	AFIO->EXTICR[2] &= ~AFIO_EXTICR3_EXTI10;
	AFIO->EXTICR[2] |=  AFIO_EXTICR3_EXTI10_PB;
	EXTI->IMR  |= (1<<10);
	EXTI->RTSR |= (1<<10);   // фронт
	// EXTI->FTSR |= (1<<10);   // спад (если нужно)
	NVIC_EnableIRQ(EXTI15_10_IRQn);
}

extern "C" void EXTI15_10_IRQHandler(void) {
	if (EXTI->PR & (1<<10)) {
		EXTI->PR = (1<<10);
		bool A = (GPIOB->IDR & (1<<10)) != 0;
		bool B = (GPIOB->IDR & (1<<11)) != 0;
		Setup::motor1Callback(A, B);
	}
}

extern "C" void TIM1_UP_IRQHandler(void){
	if (TIM1->SR & TIM_SR_UIF){ 
		TIM1->SR &= ~TIM_SR_UIF; 
		Setup::timer10ms();
	}
}

void Setup::invoke() {
	setupPin();
	setupPWMandTimer();
	setupInterupt();
}
