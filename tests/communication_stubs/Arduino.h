#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <deque>
constexpr int LOW=0,HIGH=1,INPUT=0,OUTPUT=1,HEX=16;
constexpr int INPUT_PULLUP=2, RISING=3, FALLING=2, CHANGE=1;
int digitalRead(int pin);
void delayMicroseconds(unsigned int us);
unsigned long pulseIn(int pin,int level,unsigned long timeout);
constexpr int MSBFIRST=1,LSBFIRST=0;
unsigned long millis();
void delay(unsigned long ms);
void pinMode(int pin,int mode);
void digitalWrite(int pin,int value);
class SerialUART {
public:
  bool started=false;
  int tx=-1,rx=-1;
  std::deque<uint8_t> queue;
  std::string sent;
  bool setTX(int p) { tx=p; return true; }
  bool setRX(int p) { rx=p; return true; }
  void begin(unsigned long) { started=true; }
  void end() { started=false; }
  int available() { return static_cast<int>(queue.size()); }
  int peek() { return queue.empty()?-1:queue.front(); }
  int read() { int v=peek(); if(v>=0) queue.pop_front(); return v; }
  size_t write(uint8_t v) { sent+=static_cast<char>(v); return 1; }
  size_t write(const uint8_t* p,size_t n) { for(size_t i=0;i<n;++i)write(p[i]); return n; }
  void flush() {}
};
class USBSerial:public SerialUART {
public:
  bool connected=true;
  explicit operator bool() { return connected; }
  void print(const char* p) { sent+=p; }
  void print(int v) { sent+=std::to_string(v); }
  void print(unsigned long v) { sent+=std::to_string(v); }
  void println(const char* p) { print(p); sent+="\r\n"; }
  void println(int v) { print(v); sent+="\r\n"; }
  void println(unsigned int v,int) { sent+=std::to_string(v); sent+="\r\n"; }
};
extern SerialUART Serial1,Serial2;
extern USBSerial Serial;
