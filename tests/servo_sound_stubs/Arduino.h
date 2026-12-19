#pragma once
#include "../servo_hotfix_stubs/Arduino.h"
void tone(uint8_t pin, unsigned int frequency, unsigned long duration = 0);
void noTone(uint8_t pin);
