#pragma once
#include <stdint.h>
constexpr int LOW = 0;
constexpr int HIGH = 1;
unsigned long millis();
void delay(unsigned long ms);
int digitalRead(int pin);
