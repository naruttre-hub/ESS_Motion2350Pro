#pragma once
#include "../motor_stubs/Arduino.h"
constexpr int LOW=0,HIGH=1,INPUT_PULLUP=2,INPUT_PULLDOWN=3;
void pinMode(int pin,int mode);
int digitalRead(int pin);
int analogRead(int pin);
void analogReadResolution(int bits);
