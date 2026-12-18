#pragma once
#include "Arduino.h"
constexpr uint8_t SPI_MODE0=0,SPI_MODE1=1,SPI_MODE2=2,SPI_MODE3=3;
class SPISettings {
public:
  SPISettings(uint32_t,int,uint8_t) {}
};
class SPIClassRP2040 {
public:
  bool started=false, active=false;
  bool setSCK(int) { return true; }
  bool setTX(int) { return true; }
  bool setRX(int) { return true; }
  void begin(bool) { started=true; }
  void end() { started=false; }
  void beginTransaction(SPISettings) { active=true; }
  void endTransaction() { active=false; }
  uint8_t transfer(uint8_t v) { return v^0xFF; }
  uint16_t transfer16(uint16_t v) { return v^0xFFFF; }
};
extern SPIClassRP2040 SPI;
