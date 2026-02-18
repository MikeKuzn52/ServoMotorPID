#ifndef __SETUP_H
#define __SETUP_H

class Setup {
public:
	static void (*motor1Callback)(bool, bool);
	static void (*timer10ms)();
	static void invoke();
};

#endif /* __SETUP_H */
