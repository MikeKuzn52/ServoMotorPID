//#define MOTOR_DEBUG

#include <cstdint>
#include <algorithm>
#include <cmath>
#include "motorLogic.h"

void MotorLogic::setPosition(int32_t p) { targetPos = p; }

// ISR: вызывай на фронте A (или на обоих фронтах для x2/x4)
void MotorLogic::detect(bool A, bool B) {
	// направление: если A==B -> +, иначе -
	if (A == B) pos++; else pos--;
}

// вызывать таймером каждые dt_ms
void MotorLogic::update() {
	// --- скорость из позиции ---
	int32_t p = pos;
	speed = p - lastPos; // заменить с фильтром ++++
	lastPos = p;

	// --- позиционный контур: targetPos -> targetSpeed ---
	int32_t errorPos = targetPos - p;
	if (std::abs(errorPos) <= DEAD_POS) {
		// близко к цели: хотим скорость 0
		targetSpeed = 0;
	} else {
		int32_t startTargetSpeed = (errorPos > 0) - (errorPos < 0);
		int32_t newTargetSpeed = startTargetSpeed + (int32_t)std::lround(Kp_pos * (float)errorPos);
		newTargetSpeed = std::clamp<int32_t>(newTargetSpeed, -SPD_MAX, SPD_MAX);

		// ограничиель ускорения
		int32_t ds = newTargetSpeed - targetSpeed;
		ds = std::clamp<int32_t>(ds, -ACC_MAX, ACC_MAX);
		targetSpeed += ds;
	}

	// --- скоростной контур: targetSpeed -> PWM (PI) ---
	int32_t errorSpeed = targetSpeed - speed;

	// deadband по скорости (убирает дрожь)
	if (std::abs(errorSpeed) <= DEAD_SPD && std::abs(errorPos) <= DEAD_POS) {
		setter(0);
		lastPwm = 0;
		maxSpeed = 0;
		return;
	}

	maxSpeed = std::max(maxSpeed, std::abs(speed));

	// Торможение (начало торможения зависит от скорости)
	int32_t brakingPos = BRAKE_POS * maxSpeed / SPD_MAX;
	if (std::abs(errorPos) <= brakingPos) {
		lastPwm = lastPwm /2 * errorPos / brakingPos;
	}
	// Супер разгон
	if (std::abs(errorSpeed) > SPD_MAX / 2) {
		if (errorPos > 0) lastPwm = PWM_MAX - PWM_MIN;
		else lastPwm = -PWM_MAX + PWM_MIN;
	}

	float u = Kp_spd * (float)errorSpeed;
	int pwm = (int)std::lround(u) + lastPwm;

	// если очень близко к цели — гасим
	if (std::abs(errorPos) <= DEAD_POS && std::abs(speed) <= DEAD_SPD) pwm = 0;

	pwm = std::clamp(pwm, -PWM_MAX + PWM_MIN, PWM_MAX - PWM_MIN);

#ifdef MOTOR_DEBUG
	if ((i > 0 || std::abs(pwm) > 10) && i < 200) {
		Save t = Save{
		  speed,
		  targetSpeed,
		  errorPos,
		  pwm ,
		  lastPwm
	  };

	  save[i] = t;
	  i++;
	}
#endif

	lastPwm = pwm;
	if (pwm > 0) pwm += PWM_MIN;
	if (pwm < 0) pwm -= PWM_MIN;
	setter(pwm);
}
