#pragma once
#include <stdint.h>
void delay(unsigned long ms);
void tone(uint8_t pin, unsigned int frequency, unsigned long duration = 0);
void noTone(uint8_t pin);
