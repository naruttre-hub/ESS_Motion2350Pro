#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <Wire.h>
#include <SPI.h>
#include <cstring>

namespace {
constexpr size_t i2cMax = 32;
constexpr size_t transferMax = 4096;
constexpr int invalidError = -1;
constexpr int notReadyError = -2;
constexpr int shortError = -3;
constexpr int timeoutError = -4;
TwoWire* bus = nullptr;
SerialUART* uart = nullptr;
SPIClassRP2040* spi = nullptr;
int i2cPins[2] = {-1,-1};
int uartPins[2] = {-1,-1};
int spiPins[3] = {-1,-1,-1};
int selectedCS = -1;
int reservedCS = -1;
bool transaction = false;
bool usbStarted = false;
bool debugOn = false;
bool debugTime = false;
int debugLevel = 1;
uint32_t busClock = 100000;
uint32_t uartTimeout = 1000;
int lastError = 0;

using ess_detail::PinOwner;
bool availablePin(int pin, PinOwner owner) {
  return ess_detail::canClaimPin(pin,owner) && !servoAttached(pin);
}
void releaseBus(const int* pins,int count,PinOwner owner) {
  for(int i=0;i<count;++i) {
    if(ess_detail::pinOwner(pins[i])!=owner) continue;
    pinMode(pins[i],INPUT);
    ess_detail::releasePin(pins[i],owner);
  }
}
bool validAddress(int a) { return a>=0x08 && a<=0x77; }
bool validByte(int v) { return v>=0 && v<=255; }
bool checkI2C(int address) {
  if(!bus) { lastError=notReadyError; return false; }
  if(!validAddress(address)) { lastError=invalidError; return false; }
  lastError=0;
  bus->clearTimeoutFlag();
  return true;
}
bool finishI2C(int code) {
  lastError=bus->getTimeoutFlag()?timeoutError:code;
  return lastError==0;
}
bool validBuffer(const void* p,size_t n,size_t maximum) {
  return n<=maximum && (n==0 || p!=nullptr);
}
bool debugReady() { return debugOn && debugLevel>0 && usbStarted; }
void prefix() {
  if(debugTime) {
    Serial.print("["); Serial.print(static_cast<unsigned long>(millis())); Serial.print("] ");
  }
}
}

void i2cBegin(int sda,int scl) {
  if(bus || !availablePin(sda,PinOwner::I2C)||!availablePin(scl,PinOwner::I2C)||sda==scl) return;
  // RP2350 hardware I2C pin pairs.
  if(sda%2!=0 || scl%2!=1 || (sda/2)%2!=(scl/2)%2) return;
  TwoWire* next=(sda%4==0)?&Wire:&Wire1;
  if(!next->setSDA(sda)||!next->setSCL(scl)) return;
  const int pins[]={sda,scl};
  if(!ess_detail::claimPins(pins,2,PinOwner::I2C)) return;
  next->begin();
  next->setClock(busClock);
  next->setTimeout(25,false);
  bus=next; i2cPins[0]=sda; i2cPins[1]=scl;
  lastError=0;
}
void i2cEnd() {
  if(!bus) return;
  bus->end(); releaseBus(i2cPins,2,PinOwner::I2C); bus=nullptr;
  i2cPins[0]=i2cPins[1]=-1;
}
void i2cSetClock(uint32_t hz) {
  if(hz<10000 || hz>400000) return;
  busClock=hz; if(bus) bus->setClock(hz);
}
uint32_t i2cClock() { return busClock; }
bool i2cProbe(int address) {
  if(!checkI2C(address)) return false;
  bus->beginTransmission(static_cast<uint8_t>(address));
  return finishI2C(bus->endTransmission(true));
}
int i2cWrite(int address,const uint8_t* src,size_t length) {
  if(!checkI2C(address)) return -1;
  if(!validBuffer(src,length,i2cMax)) { lastError=invalidError; return -1; }
  if(length==0) return 0;
  bus->beginTransmission(static_cast<uint8_t>(address));
  size_t written=bus->write(src,length);
  // Do not send a partial queued buffer when the enqueue failed.
  if(written!=length) {
    bus->beginTransmission(static_cast<uint8_t>(address));
    lastError=shortError; return -1;
  }
  return finishI2C(bus->endTransmission(true))?static_cast<int>(written):-1;
}
bool i2cWriteByte(int address,int data) {
  if(!validByte(data)) { lastError=invalidError; return false; }
  uint8_t v=static_cast<uint8_t>(data); return i2cWrite(address,&v,1)==1;
}
int i2cRead(int address,uint8_t* dst,size_t length) {
  if(!checkI2C(address)) return -1;
  if(!validBuffer(dst,length,i2cMax)) { lastError=invalidError; return -1; }
  if(length==0) return 0;
  size_t received=bus->requestFrom(static_cast<uint8_t>(address),length,true);
  size_t n=0;
  while(n<length && n<received && bus->available()>0) {
    int v=bus->read(); if(v<0) break; dst[n++]=static_cast<uint8_t>(v);
  }
  if(bus->getTimeoutFlag()) { lastError=timeoutError; return n?static_cast<int>(n):-1; }
  if(n!=length) lastError=shortError;
  return static_cast<int>(n);
}
int i2cReadByte(int address) {
  uint8_t v=0; return i2cRead(address,&v,1)==1 && lastError==0?v:-1;
}
int i2cReadReg(int address,int reg) {
  if(!validByte(reg)) { lastError=invalidError; return -1; }
  if(!checkI2C(address)) return -1;
  bus->beginTransmission(static_cast<uint8_t>(address));
  if(bus->write(static_cast<uint8_t>(reg))!=1) {
    bus->beginTransmission(static_cast<uint8_t>(address));
    lastError=shortError; return -1;
  }
  if(!finishI2C(bus->endTransmission(false))) return -1;
  return i2cReadByte(address);
}
bool i2cWriteReg(int address,int reg,int data) {
  if(!validByte(reg)||!validByte(data)) { lastError=invalidError; return false; }
  uint8_t v[2]={static_cast<uint8_t>(reg),static_cast<uint8_t>(data)};
  return i2cWrite(address,v,2)==2;
}
int i2cLastError() { return lastError; }

void uartBegin(int tx,int rx,uint32_t baud) {
  if(uart || !availablePin(tx,PinOwner::UART)||!availablePin(rx,PinOwner::UART)||tx==rx||baud<300||baud>2000000) return;
  if(tx%4!=0||rx%4!=1) return;
  // GP0/1 and GP16/17 use UART0; GP4/5 use UART1.
  // Restrict to the F2 TX/RX assignments listed on the board pinout.
  const bool useUart1=tx==4;
  if(useUart1!=(rx==5)) return;
  SerialUART* next=useUart1?&Serial2:&Serial1;
  if(!next->setTX(tx)||!next->setRX(rx)) return;
  const int pins[]={tx,rx};
  if(!ess_detail::claimPins(pins,2,PinOwner::UART)) return;
  next->begin(baud);
  uart=next; uartPins[0]=tx; uartPins[1]=rx;
}
void uartEnd() {
  if(!uart) return;
  uart->end(); releaseBus(uartPins,2,PinOwner::UART); uart=nullptr;
  uartPins[0]=uartPins[1]=-1;
}
int uartAvailable() { return uart?uart->available():0; }
int uartRead() { return uart?uart->read():-1; }
int uartPeek() { return uart?uart->peek():-1; }
int uartWrite(int data) {
  return uart&&validByte(data)?static_cast<int>(uart->write(static_cast<uint8_t>(data))):-1;
}
int uartWrite(const uint8_t* src,size_t length) {
  if(!uart||!validBuffer(src,length,transferMax)) return -1;
  return length?static_cast<int>(uart->write(src,length)):0;
}
int uartPrint(const char* message) {
  if(!uart||!message) return -1;
  size_t n=0; while(n<transferMax && message[n]) ++n;
  if(n==transferMax) return -1;
  return uartWrite(reinterpret_cast<const uint8_t*>(message),n);
}
int uartPrintln(const char* message) {
  int n=uartPrint(message); if(n<0) return -1;
  const uint8_t newline[2]={13,10};
  int extra=uartWrite(newline,2); return extra<0?-1:n+extra;
}
void uartFlush() { if(uart) uart->flush(); }
void uartSetTimeout(uint32_t ms) { uartTimeout=ms; }
int uartReadBytes(uint8_t* dst,size_t length) {
  if(!uart||!validBuffer(dst,length,transferMax)) return -1;
  uint32_t started=static_cast<uint32_t>(millis());
  size_t n=0;
  while(n<length) {
    int v=uart->read();
    if(v>=0) dst[n++]=static_cast<uint8_t>(v);
    if(n==length || static_cast<uint32_t>(millis())-started>=uartTimeout) break;
    if(v<0) delay(1);
  }
  return static_cast<int>(n);
}

void spiBegin(int sck,int mosi,int miso) {
  if(spi||!availablePin(sck,PinOwner::SPI)||!availablePin(mosi,PinOwner::SPI)||!availablePin(miso,PinOwner::SPI)||
     sck==mosi||sck==miso||mosi==miso) return;
  // External SPI0 pins: RX GP0/4/16, SCK GP2/6/18, TX GP3/7/19.
  if(sck%4!=2||mosi%4!=3||miso%4!=0) return;
  SPIClassRP2040* next=&SPI;
  if(!next->setSCK(sck)||!next->setTX(mosi)||!next->setRX(miso)) return;
  const int pins[]={sck,mosi,miso};
  if(!ess_detail::claimPins(pins,3,PinOwner::SPI)) return;
  next->begin(false);
  spi=next; spiPins[0]=sck; spiPins[1]=mosi; spiPins[2]=miso;
}
void spiRelease(int cs) {
  if(!spi||cs<0||cs!=reservedCS||ess_detail::pinOwner(cs)!=PinOwner::ChipSelect) return;
  digitalWrite(cs,HIGH); selectedCS=-1;
}
void spiEndTransaction() {
  if(!spi||!transaction) return;
  if(selectedCS>=0) spiRelease(selectedCS);
  spi->endTransaction(); transaction=false;
}
void spiEnd() {
  if(!spi) return;
  spiEndTransaction();
  if(reservedCS>=0) {
    digitalWrite(reservedCS,HIGH); pinMode(reservedCS,INPUT);
    ess_detail::releasePin(reservedCS,PinOwner::ChipSelect);
  }
  spi->end(); releaseBus(spiPins,3,PinOwner::SPI);
  spi=nullptr; reservedCS=selectedCS=-1;
  for(int& p:spiPins) p=-1;
}
void spiSelect(int cs) {
  if(!spi||!transaction||selectedCS>=0) return;
  if(cs!=reservedCS) {
    if(!availablePin(cs,PinOwner::ChipSelect) || !ess_detail::claimPin(cs,PinOwner::ChipSelect)) return;
    if(reservedCS>=0) {
      digitalWrite(reservedCS,HIGH); pinMode(reservedCS,INPUT);
      ess_detail::releasePin(reservedCS,PinOwner::ChipSelect);
    }
    digitalWrite(cs,HIGH); pinMode(cs,OUTPUT); digitalWrite(cs,HIGH);
    reservedCS=cs;
  }
  digitalWrite(cs,LOW); selectedCS=cs;
}
void spiBeginTransaction(uint32_t hz,int mode,bool msbFirst) {
  if(!spi||transaction||hz<1000||hz>10000000||mode<0||mode>3) return;
  const uint8_t modes[]={SPI_MODE0,SPI_MODE1,SPI_MODE2,SPI_MODE3};
  spi->beginTransaction(SPISettings(hz,msbFirst?MSBFIRST:LSBFIRST,modes[mode]));
  transaction=true;
}
int spiTransfer(int data) {
  return spi&&transaction&&validByte(data)?spi->transfer(static_cast<uint8_t>(data)):-1;
}
int spiTransfer16(int word) {
  return spi&&transaction&&word>=0&&word<=65535?spi->transfer16(static_cast<uint16_t>(word)):-1;
}
void spiTransfer(const uint8_t* src,uint8_t* dst,size_t length) {
  if(!spi||!transaction||length>transferMax||(!src&&!dst)) return;
  for(size_t i=0;i<length;++i) {
    uint8_t value=spi->transfer(src?src[i]:0xFF);
    if(dst) dst[i]=value;
  }
}

void serialBegin(uint32_t baud) { if(baud) { Serial.begin(baud); usbStarted=true; } }
int serialAvailable() { return usbStarted?Serial.available():0; }
int serialRead() { return usbStarted?Serial.read():-1; }
int serialPeek() { return usbStarted?Serial.peek():-1; }
void serialPrint(const char* message) { if(usbStarted&&message) Serial.print(message); }
void serialPrint(int value) { if(usbStarted) Serial.print(value); }
void serialPrintln(const char* message) { if(usbStarted&&message) Serial.println(message); }
void serialPrintln(int value) { if(usbStarted) Serial.println(value); }
void serialFlush() { if(usbStarted) Serial.flush(); }
bool serialReady() { return usbStarted && static_cast<bool>(Serial); }
void debugEnable(bool on) { debugOn=on; }
bool debugEnabled() { return debugOn; }
void debugSetLevel(int level) { if(level>=0&&level<=3) debugLevel=level; }
int debugGetLevel() { return debugLevel; }
void debugPrint(const char* message) { if(debugReady()&&message) { prefix(); Serial.print(message); } }
void debugPrintln(const char* message) { if(debugReady()&&message) { prefix(); Serial.println(message); } }
void debugValue(const char* label,int value) {
  if(debugReady()&&label) { prefix(); Serial.print(label); Serial.print(": "); Serial.println(value); }
}
void debugHex(int value) { if(debugReady()) { prefix(); Serial.println(static_cast<unsigned int>(value),HEX); } }
void debugTimestamp() { if(debugReady()) { Serial.print("["); Serial.print(static_cast<unsigned long>(millis())); Serial.print("] "); } }
void debugFlush() { if(debugReady()) Serial.flush(); }
void debugSetTimestamp(bool on) { debugTime=on; }
