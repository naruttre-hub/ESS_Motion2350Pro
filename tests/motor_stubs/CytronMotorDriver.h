#pragma once
#include <stdint.h>
#include <cassert>
enum MODE { PWM_DIR, PWM_PWM };
void writeMotor(int channel,int speed);
class CytronMD {
  int channel;
public:
  CytronMD(MODE mode,uint8_t pin1,uint8_t pin2):channel((pin1-8)/2) {
    assert(mode==PWM_PWM && pin1>=8 && pin1<=14 && pin1%2==0 && pin2==pin1+1);
  }
  void setSpeed(int16_t speed) { assert(speed>=-255 && speed<=255); writeMotor(channel,speed); }
};
