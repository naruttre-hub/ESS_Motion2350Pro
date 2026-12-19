#pragma once
#define PWM_PWM 0
#define PIN_M1A 8
#define PIN_M1B 9
#define PIN_M2A 10
#define PIN_M2B 11
#define PIN_M3A 12
#define PIN_M3B 13
#define PIN_M4A 14
#define PIN_M4B 15
class CytronMD {
public:
  CytronMD(int,int,int) {}
  void setSpeed(int) {}
};
