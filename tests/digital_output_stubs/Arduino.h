#pragma once
#include <stdint.h>
constexpr int LOW = 0;
constexpr int HIGH = 1;
constexpr int OUTPUT = 1;
unsigned long millis();
void delay(unsigned long ms);
void pinMode(int pin, int mode);
void digitalWrite(int pin, int value);
