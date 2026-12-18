#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <Wire.h>
#include <SPI.h>
#include <cassert>
#include <cstdio>

using ess_detail::PinOwner;
using ess_detail::pinOwner;
SerialUART Serial1,Serial2;
USBSerial Serial;
TwoWire Wire,Wire1;
SPIClassRP2040 SPI;
int attachFailures=0;
uint32_t clockMs=0;
int levels[20]={},modes[20]={},writes[20]={};
unsigned long millis(){return clockMs;}
void delay(unsigned long ms){clockMs+=ms;}
void delayMicroseconds(unsigned int){}
void pinMode(int p,int m){assert(p>=0&&p<20);modes[p]=m;}
void digitalWrite(int p,int v){assert(p>=0&&p<20);levels[p]=v;++writes[p];}
int digitalRead(int p){assert(p>=0&&p<20);return levels[p];}
void pulse(int p,int){assert(pinOwner(p)==PinOwner::Servo);}
unsigned long pulseIn(int p,int,unsigned long){assert(pinOwner(p)==PinOwner::Sonar);return 1000;}
void safetyPoll(){}
int motorTarget(MotorChannel){return 0;}
int motorOutput(MotorChannel){return 0;}

int main(){
  for(int p=8;p<16;++p)assert(pinOwner(p)==PinOwner::Motor);
  assert(pinOwner(20)==PinOwner::Button&&pinOwner(21)==PinOwner::Button);
  assert(pinOwner(22)==PinOwner::Buzzer&&pinOwner(23)==PinOwner::RGB);
  assert(pinOwner(24)==PinOwner::USBHost&&pinOwner(25)==PinOwner::USBHost);
  assert(pinOwner(26)==PinOwner::Line&&pinOwner(27)==PinOwner::Line);
  assert(pinOwner(28)==PinOwner::Reserved&&pinOwner(29)==PinOwner::VIN);
  for(int p=8;p<16;++p)assert(!ess_detail::claimPin(p,PinOwner::UART));
  assert(!ess_detail::claimPin(29,PinOwner::Input));
  assert(!ess_detail::claimPin(-1,PinOwner::Led));
  ledBlinkStart(0,5,5);
  assert(pinOwner(0)==PinOwner::Led&&ledBlinkActive(0));
  servoAttach(0);
  assert(servoAttached(0)&&pinOwner(0)==PinOwner::Servo&&!ledBlinkActive(0)&&levels[0]==LOW);
  int count=writes[0];
  delay(10);ledUpdate();ledOn(0);inputBegin(0,true);
  assert(writes[0]==count&&!inputConfigured(0));
  servoDetach(0);assert(pinOwner(0)==PinOwner::Free&&modes[0]==INPUT);
  ledUpdate();ledOnAll();assert(writes[0]==count);
  ledOn(0);assert(pinOwner(0)==PinOwner::Led);
  inputBegin(0,true);assert(inputConfigured(0)&&pinOwner(0)==PinOwner::Input);
  count=writes[0];ledOff(0);servo360Attach(0,1500);
  assert(writes[0]==count&&!servoAttached(0));
  inputDetach(0);assert(pinOwner(0)==PinOwner::Free);
  ledBlinkStart(1,5,5);
  attachFailures=1;servoAttach(1);
  assert(!servoAttached(1)&&pinOwner(1)==PinOwner::Free&&!ledBlinkActive(1));
  servo360Attach(1,1500);assert(servoAttached(1));servoDetach(1);
  assert(pinOwner(1)==PinOwner::Free);
  // Multi-pin conflict must not cancel an unrelated LED.
  ledBlinkStart(0,5,5);inputBegin(1,true);
  uartBegin(0,1,9600);assert(!Serial1.started&&ledBlinkActive(0)&&pinOwner(0)==PinOwner::Led);
  inputDetach(1);uartBegin(0,1,9600);
  assert(Serial1.started&&pinOwner(0)==PinOwner::UART&&!ledBlinkActive(0));
  i2cBegin(0,1);assert(!Wire.started);
  uartEnd();assert(pinOwner(0)==PinOwner::Free&&pinOwner(1)==PinOwner::Free);
  uartBegin(4,1,9600);assert(!Serial1.started&&!Serial2.started);
  uartBegin(4,5,9600);assert(Serial2.started&&pinOwner(4)==PinOwner::UART);uartEnd();
  i2cBegin(16,17);assert(Wire.started&&pinOwner(16)==PinOwner::I2C);
  spiBegin(18,19,16);assert(!SPI.started&&pinOwner(18)==PinOwner::Free);
  i2cEnd();assert(pinOwner(16)==PinOwner::Free);
  spiBegin(18,19,4);assert(SPI.started&&pinOwner(4)==PinOwner::SPI);
  spiBeginTransaction(1000000,0,true);spiRelease(-1);
  spiSelect(4);assert(pinOwner(4)==PinOwner::SPI);
  ledOn(5);spiSelect(5);assert(pinOwner(5)==PinOwner::ChipSelect&&levels[5]==LOW);
  ledOn(5);assert(levels[5]==LOW);
  spiEndTransaction();assert(levels[5]==HIGH);
  spiEnd();assert(pinOwner(5)==PinOwner::Free&&pinOwner(18)==PinOwner::Free);
  // Sonar owns two pins independently of communications; reuse/swapping works.
  sonarBegin(0,1);assert(pinOwner(0)==PinOwner::Sonar&&pinOwner(1)==PinOwner::Sonar);
  assert(sonarPulseUs()==1000);
  inputBegin(2,true);sonarBegin(1,2);
  assert(pinOwner(0)==PinOwner::Sonar&&pinOwner(2)==PinOwner::Input);
  inputDetach(2);sonarBegin(1,2);
  assert(pinOwner(0)==PinOwner::Free&&pinOwner(1)==PinOwner::Sonar&&pinOwner(2)==PinOwner::Sonar);
  sonarBegin(2,1);assert(pinOwner(1)==PinOwner::Sonar&&pinOwner(2)==PinOwner::Sonar);
  uartBegin(0,1,9600);assert(!Serial1.started&&pinOwner(0)==PinOwner::Free);
  assert(!ess_detail::releasePin(1,PinOwner::UART));
  assert(pinOwner(1)==PinOwner::Sonar);
  std::puts("GPIO ownership integration tests passed");
}
