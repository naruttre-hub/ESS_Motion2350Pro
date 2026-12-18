#pragma once
#include <stdint.h>
unsigned long millis();
void delay(unsigned long ms);

constexpr int INPUT=0;
void pinMode(int pin,int mode);
