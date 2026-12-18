#pragma once
#include <stdint.h>
constexpr int LOW=0, HIGH=1, INPUT=0, INPUT_PULLUP=2;
constexpr int RISING=3, FALLING=2, CHANGE=1;
unsigned long millis();
void delay(unsigned long ms);
void pinMode(int pin,int mode);
int digitalRead(int pin);
