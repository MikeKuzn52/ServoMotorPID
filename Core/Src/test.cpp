/*
Тест с большими скоростями: небольшой дребег в конце иногда есть. В ЧПУ  скорее всего не будет
//testBigSteps();
Тест со средними скоростями: вроде норм 
//testMidlSteps();
Тест с небольшими скоростями: вроде норм
//testMiniSteps();
Зажимаем и setPosition(15); : мгновенно на максимальную мощность
Зажимаем и setPosition(5); : быстно на максимальную мощность
*/

void delay(int t = 800000) {for(volatile int i=0;i<t;i++);}

void testMiniSteps() {
    delay(800000);
    motor1.setPosition(3);
    delay(800000);
    motor1.setPosition(6);
    delay(800000);
    motor1.setPosition(9);
    delay(800000);
    motor1.setPosition(12);
    delay(800000);
    motor1.setPosition(15);
    delay(800000);
    motor1.setPosition(18);
    delay(800000);
    motor1.setPosition(15);
    delay(800000);
    motor1.setPosition(12);
    delay(800000);
    motor1.setPosition(9);
    delay(800000);
    motor1.setPosition(6);
    delay(800000);
    motor1.setPosition(3);
    delay(800000);
    motor1.setPosition(0);
}

void testMidlSteps() {
    delay(800000);
    motor1.setPosition(10);
    delay(800000);
    motor1.setPosition(20);
    delay(800000);
    motor1.setPosition(30);
    delay(800000);
    motor1.setPosition(40);
    delay(800000);
    motor1.setPosition(50);
    delay(800000);
    motor1.setPosition(60);
    delay(800000);
    motor1.setPosition(70);
    delay(800000);
    motor1.setPosition(60);
    delay(800000);
    motor1.setPosition(50);
    delay(800000);
    motor1.setPosition(40);
    delay(800000);
    motor1.setPosition(30);
    delay(800000);
    motor1.setPosition(20);
}

void testBigSteps() {
    delay(8000000);
    motor1.setPosition(500);
    delay(8000000);
    motor1.setPosition(-500);
}