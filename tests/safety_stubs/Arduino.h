#pragma once
#include <stdint.h>
constexpr int LOW=0,HIGH=1,INPUT_PULLUP=2,INPUT_PULLDOWN=3;
unsigned long millis();
void pinMode(int pin,int mode);
int digitalRead(int pin);
