#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>

int begins=0, shows=0;
uint32_t visible[2]={};
uint64_t waited=0;
void delay(unsigned long ms) { waited += ms; }

int main() {
  assert(rgbGetBrightness()==25 && rgbGetColor(0)==0);
  rgbSet(-1,1,2,3); rgbSetPacked(2,0xFFFFFF);
  rgbFill(-1,2,1,2,3); rgbFill(0,0,1,2,3);
  assert(begins==0 && shows==0 && rgbGetColor(-1)==0);
  rgbSet(0,300,-10,128);
  assert(begins==1 && shows==1);
  assert(rgbGetColor(0)==0xFF0080 && visible[0]==0x400020);
  rgbSetPacked(1,0xAA123456);
  assert(rgbGetColor(1)==0x123456);
  rgbBrightness(100);
  assert(visible[0]==0xFF0080 && visible[1]==0x123456);
  rgbBrightness(-1);
  assert(rgbGetBrightness()==0 && visible[0]==0 && rgbGetColor(1)==0x123456);
  rgbBrightness(101);
  assert(rgbGetBrightness()==100 && visible[1]==0x123456);
  rgbFill(1,2147483647,1,2,3);
  assert(visible[0]==0xFF0080 && visible[1]==0x010203);
  rgbAll(4,5,6);
  assert(visible[0]==0x040506 && visible[1]==0x040506);
  rgbOff(1);
  assert(visible[1]==0 && visible[0]==0x040506);
  int before=shows;
  rgbClear();
  assert(shows==before && visible[0]==0x040506 && rgbGetColor(0)==0);
  rgbShow();
  assert(visible[0]==0 && visible[1]==0);
  rgbSetPacked(1,0x112233);
  rgbBlink(0,0xFFFFFF,7,3);
  assert(waited==42 && rgbGetColor(0)==0 && visible[1]==0x112233);
  rgbBlink(0,0xFFFFFF,0,3);
  rgbBlink(0,0xFFFFFF,9,-1);
  assert(waited==42 && visible[0]==0);
  rgbFade(0,0x123456,0);
  assert(visible[0]==0x123456 && waited==42);
  rgbFade(0,0xABCDEF,101);
  assert(waited==143 && visible[0]==0xABCDEF && visible[1]==0x112233);
  rgbFade(0,0,1);
  assert(waited==144 && visible[0]==0);
  rgbRainbow(97);
  assert(waited==241 && rgbGetColor(0)==0xFF0000 && rgbGetColor(1)==0x007F80);
  rgbRainbow(0);
  assert(waited==241);
  rgbStatus(1); assert(visible[0]==0x0000FF);
  rgbStatus(2); assert(visible[1]==0x00FF00);
  rgbStatus(3); assert(visible[0]==0xFF8000);
  rgbStatus(4); assert(visible[1]==0xFF0000);
  rgbStatus(5); assert(visible[0]==0x00FFFF);
  rgbStatus(-1); assert(visible[0]==0 && visible[1]==0);
  rgbAll(255,255,255); rgbOffAll();
  assert(visible[0]==0 && visible[1]==0 && begins==1);
  std::puts("RGB tests passed");
}
