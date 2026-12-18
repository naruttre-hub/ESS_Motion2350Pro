#pragma once
#include <stdint.h>
#include <cassert>
constexpr int NEO_GRB = 1;
constexpr int NEO_KHZ800 = 2;
extern int begins, shows;
extern uint32_t visible[2];
class Adafruit_NeoPixel {
  uint32_t pending[2] = {};
public:
  Adafruit_NeoPixel(int count,int pin,int mode) {
    assert(count==2 && pin==23 && mode==NEO_GRB+NEO_KHZ800);
  }
  void begin() { ++begins; }
  void setPixelColor(int i,uint8_t r,uint8_t g,uint8_t b) {
    assert(i>=0 && i<2);
    pending[i]=(uint32_t(r)<<16)|(uint32_t(g)<<8)|b;
  }
  void show() {
    ++shows;
    for(int i=0;i<2;++i) visible[i]=pending[i];
  }
};
