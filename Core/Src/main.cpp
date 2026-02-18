#include "stm32f103xb.h"
#include <stdbool.h>
#include "setup.h"
#include "motorLogic.h"
/*
A11, A12 - Мотор1
 A9, A10 - Мотор2
PB10, PB11 - Датчики A, B Мотора 1
*/

// val - power from -3600 to 3600
void setMotor1(int val) {
	if (val > 0) {
		TIM1->CCR4 = val;
		GPIOA->BSRR = GPIO_BSRR_BR12;
	} else {
		// on val == 0 PWM pin mast be 1
		TIM1->CCR4 = 3600 + val;
		GPIOA->BSRR = GPIO_BSRR_BS12;
	}
}

MotorLogic motor1;

inline void motor1_tramp(bool a,bool b) {
	motor1.detect(a,b);
}

inline void timer10mc_tramp() {
				motor1.update();
}

extern "C" int main(void) {
	Setup::motor1Callback = motor1_tramp;
	Setup::timer10ms = timer10mc_tramp;
	Setup::invoke();
	motor1.setSetter(setMotor1);
	motor1.setPosition(0);

	while(1){
	}
}
