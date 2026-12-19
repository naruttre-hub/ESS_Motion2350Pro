#pragma once
#include <stdint.h>
#define LOW 0
#define HIGH 1
#define INPUT_PULLUP 2
#define OUTPUT 3
unsigned long millis();
void delay(unsigned long ms);
void pinMode(int pin, int mode);
void digitalWrite(int pin, int level);
int digitalRead(int pin);
int analogRead(int pin);
void analogReadResolution(int bits);
template<class T> T constrain(T v, T lo, T hi) { return v < lo ? lo : v > hi ? hi : v; }
