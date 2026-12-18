#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <Wire.h>
#include <SPI.h>
#include <cassert>
#include <cstdio>

SerialUART Serial1,Serial2;
USBSerial Serial;
TwoWire Wire,Wire1;
SPIClassRP2040 SPI;
uint32_t clockMs=0;
bool servo[8]={};
int levels[20]={};
int modes[20]={};
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { clockMs+=static_cast<uint32_t>(ms); }
void pinMode(int pin,int mode) { assert(pin>=0&&pin<20); modes[pin]=mode; }
void digitalWrite(int pin,int value) { assert(pin>=0&&pin<20); levels[pin]=value; }
bool servoAttached(int pin) { return pin>=0&&pin<8&&servo[pin]; }

int main() {
  assert(!i2cProbe(0x40)&&i2cLastError()==-2);
  i2cBegin(26,27); assert(!Wire.started);
  i2cBegin(16,17); assert(Wire.started&&ess_detail::communicationReserved(16));
  i2cSetClock(400000); assert(i2cClock()==400000&&Wire.clock==400000);
  i2cSetClock(0); assert(i2cClock()==400000);
  assert(i2cProbe(0x40)&&i2cLastError()==0);
  assert(!i2cProbe(0)&&i2cLastError()==-1);
  Wire.error=2; assert(!i2cProbe(0x40)&&i2cLastError()==2);
  Wire.error=0; Wire.nextTimeout=true;
  assert(!i2cProbe(0x40)&&i2cLastError()==-4);
  assert(i2cWriteByte(0x40,123)&&Wire.written[0]==123);
  assert(i2cWriteReg(0x40,5,99)&&Wire.written.size()==2);
  assert(!i2cWriteByte(0x40,256));
  uint8_t buf[3]={1,2,3}, dst[3]={};
  assert(i2cWrite(0x40,buf,3)==3);
  assert(i2cWrite(0x40,buf,33)==-1);
  assert(i2cWrite(0x40,nullptr,1)==-1);
  Wire.queue={7,8}; assert(i2cRead(0x40,dst,3)==2&&i2cLastError()==-3);
  assert(dst[0]==7&&dst[1]==8);
  Wire.queue={42}; assert(i2cReadByte(0x40)==42);
  assert(i2cReadByte(0x40)==-1);
  Wire.queue={11}; assert(i2cReadReg(0x40,2)==11&&!Wire.lastStop);
  uartBegin(16,17,9600); assert(!Serial1.started);
  i2cEnd(); assert(!Wire.started&&!ess_detail::communicationReserved(16));
  servo[0]=true; uartBegin(0,1,9600); assert(!Serial1.started);
  servo[0]=false; ess_detail::reserveInput(1,true);
  uartBegin(0,1,9600); assert(!Serial1.started);
  ess_detail::reserveInput(1,false);
  uartBegin(0,1,9600); assert(Serial1.started);
  assert(uartAvailable()==0&&uartRead()==-1);
  Serial1.queue={10,20,30};
  assert(uartAvailable()==3&&uartPeek()==10&&uartRead()==10);
  assert(uartWrite(65)==1&&uartWrite(buf,3)==3);
  assert(uartPrint("abc")==3&&uartPrintln("xy")==4);
  uartSetTimeout(5);
  auto start=clockMs;
  assert(uartReadBytes(dst,3)==2&&clockMs-start==5);
  assert(dst[0]==20&&dst[1]==30);
  uartFlush(); uartEnd(); assert(!Serial1.started);
  uartBegin(4,5,115200); assert(Serial2.started&&!Serial1.started);
  uartEnd();
  spiBegin(18,19,4); assert(SPI.started);
  assert(spiTransfer(1)==-1);
  spiBeginTransaction(1000000,0,true); assert(SPI.active);
  spiSelect(5); assert(levels[5]==LOW&&ess_detail::communicationReserved(5));
  assert(spiTransfer(0x55)==0xAA&&spiTransfer16(0x1234)==0xEDCB);
  spiTransfer(buf,dst,3); assert(dst[0]==254&&dst[2]==252);
  spiRelease(5); assert(levels[5]==HIGH);
  spiSelect(5); spiEndTransaction(); assert(!SPI.active&&levels[5]==HIGH);
  spiEnd(); assert(!SPI.started&&!ess_detail::communicationReserved(5));
  assert(!serialReady()&&serialRead()==-1);
  serialBegin(115200); assert(serialReady());
  Serial.queue={22}; assert(serialAvailable()==1&&serialPeek()==22&&serialRead()==22);
  serialPrint("A"); serialPrint(1); serialPrintln("B"); serialPrintln(2);
  serialFlush();
  auto n=Serial.sent.size(); debugPrintln("Hidden"); assert(Serial.sent.size()==n);
  debugEnable(true); assert(debugEnabled());
  debugSetLevel(0); debugValue("Hidden",1); assert(Serial.sent.size()==n);
  debugSetLevel(2); assert(debugGetLevel()==2);
  debugSetTimestamp(true); debugPrint("A"); debugPrintln("B");
  debugValue("Value",42); debugHex(255); debugTimestamp(); debugFlush();
  assert(Serial.sent.size()>n&&Serial.sent.find("Value: 42")!=std::string::npos);
  std::puts("Communication API tests passed");
}
