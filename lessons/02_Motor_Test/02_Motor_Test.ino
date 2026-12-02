#include <CytronMotorDriver.h>
CytronMD M1(PWM_PWM, 8, 9);
CytronMD M2(PWM_PWM, 10, 11);

void setup() {
  M1.setSpeed(0);
  M2.setSpeed(0);
  pinMode(20, INPUT_PULLUP);
}
void loop() {
  if (digitalRead(20) == LOW) {
    M1.setSpeed(100);
    M2.setSpeed(150);
  } else {
    M1.setSpeed(0);
    M2.setSpeed(0);
  }
}
