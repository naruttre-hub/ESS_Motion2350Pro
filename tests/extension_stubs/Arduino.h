#pragma once
#include <stdint.h>
constexpr int LOW=0,HIGH=1,INPUT=0,OUTPUT=1;
unsigned long millis();
void delay(unsigned long);
void delayMicroseconds(unsigned int);
void pinMode(int,int);
void digitalWrite(int,int);
unsigned long pulseIn(int,int,unsigned long);
