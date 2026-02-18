class MotorLogic {
	
	// ---- wiring ----
	void (*setter)(int pwm) = nullptr;		// -PWM_MAX..PWM_MAX (set Motor power)
	
	// ---- encoder ----
	volatile int32_t pos = 0;				 // из ISR
	//volatile int32_t pos_isr_lastA = 0;
	
	// ---- config ----
	static constexpr int PWM_MAX = 3600;
	static constexpr int PWM_MIN = 400;	   // подбери (минимум чтоб мотор трогался)
	static constexpr int DEAD_POS = 2;		// тики энкодера “мёртвая зона” по позиции. Если ошибка по позиции меньше этого числа тиков — считаем, что уже приехали, мотор не дёргаем.
	static constexpr int DEAD_SPD = 1;		// тики/период “мёртвая зона” по скорости. Если ошибка по скорости маленькая — не крутим мотор на мелких колебаниях.
	static constexpr int dt_ms   = 10;
	
	// position -> speed
	static constexpr float Kp_pos = 0.3;	 // множитель осталось до цели на Kp_pos = targetSpeed или крутизна targetSpeed.тики/период на тик ошибки. вяло доходит до цели → увеличь до 10–12. слишком резко и с перерегулированием → уменьши до 4–6
	static constexpr int   SPD_MAX = 10;	 // количество скоростей
	static constexpr int   ACC_MAX = 10;	  // огр. ускорения // тиков/период за один шаг Если колебания, уменьшить. Если медленно разгоняется увеличить
	static constexpr int   BRAKE_POS = 25;   // количество тиков/период необходимых для торможения на максимальной скорости. Уменьшает lastPwm
	// 30-58
	// speed PI -> pwm
	static constexpr float Kp_spd = 150.0f;  //10	// Он определяет, насколько сильно PWM реагирует на ошибку скорости. слишком маленький → вяло реагирует. слишком большой → будет колебаться. 20-10-6. Сначала настраивают Kp_spd, потом добавляют Ki_spd.
	static constexpr float Ki_spd = 0.0f;//1.5f;	 // “за период”, без dt в формуле. накапливает ошибку во времени. Если слишком большая → будет раскачка. Если слишком маленькая → останется недобор скорости. 0,5-3
	
	// ---- targets ----
	int32_t targetPos = 0;
	
	// ---- state ----
	int32_t lastPos = 0;
	int32_t speed = 0;						// тиков/период
	int32_t targetSpeed = 0;				  // тиков/период
	int32_t lastPwm = 0;
	int32_t maxSpeed = 0;

#ifdef MOTOR_DEBUG
	struct Save {
		int32_t speed;
		int32_t targetSpeed;
		int32_t errorPos;
		int32_t pwm;
		int32_t lastPwm;
	};
	int32_t i = 0;
	Save save[200];
#endif

public:
	// ---- API ----
	void setPosition(int32_t p);
	
	// ISR: вызывай на фронте A (или на обоих фронтах для x2/x4)
	void detect(bool A, bool B);

	// вызывать таймером каждые dt_ms
	void update();

	void setSetter(void (*set) (int val)) {
		setter = set;
	}
};
