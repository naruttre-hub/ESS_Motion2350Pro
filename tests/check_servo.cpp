#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <climits>
#include <cstdio>
#include <vector>

namespace {
uint32_t clockMs=0;
struct Event { int pin; int us; uint32_t at; };
std::vector<Event> events;
}
int attachFailures=0;
void pinMode(int pin,int mode) { assert(pin>=0 && pin<8 && mode==INPUT); }
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { clockMs+=static_cast<uint32_t>(ms); }
void pulse(int pin,int us) { events.push_back({pin,us,clockMs}); }

int main() {
  assert(!servoAttached(0) && servoRead(0)==0 && servoReadUs(0)==0);
  assert(servoGetMinAngle(0)==0 && servoGetMaxAngle(0)==180);
  assert(servoGetHome(0)==90 && servo360GetNeutral(0)==1500);
  servoAttach(-1); servoAttach(8); servoAttach(1,200,2500);
  servoAttach(1,1000,1000); servo360Attach(1,2000);
  servoWrite(0,90); servoWriteUs(0,1500); servoHome(0);
  assert(events.empty());
  attachFailures=1;
  servoAttach(0);
  assert(!servoAttached(0) && events.empty());
  servoAttach(0);
  assert(servoAttached(0) && servoRead(0)==90 && servoReadUs(0)==1500);
  auto n=events.size();
  servoAttach(0,500,2500); servo360Attach(0,1500); servoAttach(0,45);
  assert(events.size()==n);
  servoWrite(0,45); assert(servoRead(0)==45 && servoReadUs(0)==1250);
  servoWrite(0,135); assert(servoReadUs(0)==1750);
  servoWrite(0,INT_MAX); assert(servoRead(0)==180 && servoReadUs(0)==2000);
  servoWrite(0,INT_MIN); assert(servoRead(0)==0 && servoReadUs(0)==1000);
  servoWriteUs(0,UINT32_MAX); assert(servoReadUs(0)==2000 && servoRead(0)==180);
  servoWriteUs(0,0); assert(servoReadUs(0)==1000);
  servo360Write(0,255); assert(servoReadUs(0)==1000);

  servoSetRange(1,30,150);
  servoSetRange(1,160,20);
  assert(servoGetMinAngle(1)==30 && servoGetMaxAngle(1)==150);
  servoSetHome(1,180); assert(servoGetHome(1)==150);
  servoSetReverse(1,true); servoSetOffset(1,10);
  assert(servoGetReverse(1) && servoGetOffset(1)==10);
  servoAttach(1,600,2400);
  assert(servoRead(1)==90 && servoReadUs(1)==1600);
  servoWrite(1,30); assert(servoRead(1)==30 && servoReadUs(1)==2100);
  servoHome(1); assert(servoRead(1)==150 && servoReadUs(1)==1000);
  servoWriteUs(1,UINT32_MAX); assert(servoReadUs(1)==2100);
  servoSetReverse(1,false); servoSetOffset(1,INT_MAX);
  assert(servoGetOffset(1)==180);
  servoWrite(1,90); assert(servoReadUs(1)==2100);
  servoSetOffset(1,0);
  servoWrite(1,90); assert(servoReadUs(1)==1500);

  servoWrite(0,0);
  servoStartMove(0,180,100);
  servoStartMove(1,150,200);
  assert(servoMoving(0) && servoMoving(1));
  delay(50); servoUpdate();
  assert(servoRead(0)==90 && servoRead(1)==105);
  servoHold(0);
  delay(50); servoUpdate();
  assert(!servoMoving(0) && servoRead(0)==90 && servoRead(1)==120);
  delay(100); servoUpdate();
  assert(!servoMoving(1) && servoRead(1)==150);
  servoStartMove(0,0,100);
  servoWrite(0,45); assert(!servoMoving(0));
  delay(100); servoUpdate(); assert(servoRead(0)==45);
  servoStartMove(0,135,100);
  servoSetReverse(0,true);
  assert(!servoMoving(0) && servoReadUs(0)==1250);
  servoSetReverse(0,false);

  clockMs=UINT32_MAX-49;
  servoStartMove(0,145,100);
  delay(50); servoUpdate();
  assert(servoRead(0)==95 && servoMoving(0));
  delay(50); servoUpdate();
  assert(servoRead(0)==145 && !servoMoving(0));
  auto start=clockMs;
  servoMove_time(0,45,100);
  assert(clockMs-start==100 && servoRead(0)==45 && !servoMoving(0));
  start=clockMs;
  servoMove_time(0,90,-1);
  assert(clockMs==start && servoRead(0)==90);
  servoSweep(0,90,95,3);
  assert(clockMs-start==15 && servoRead(0)==95);
  servoSweep(0,95,90,2);
  assert(clockMs-start==25 && servoRead(0)==90);
  servoSweep(0,90,91,0);
  assert(clockMs-start==25 && servoRead(0)==91);
  servoHomeAll();
  assert(servoRead(0)==90 && servoRead(1)==150);

  servo360Attach(2,1480);
  assert(servoAttached(2) && servoRead(2)==0 && servoReadUs(2)==1480);
  servo360Write(2,INT_MAX); assert(servoReadUs(2)==2000);
  servo360Write(2,INT_MIN); assert(servoReadUs(2)==1000);
  servo360Write(2,128); assert(servoReadUs(2)==1741);
  servo360Write(2,-128); assert(servoReadUs(2)==1239);
  servo360SetNeutral(2,1520);
  assert(servo360GetNeutral(2)==1520 && servoReadUs(2)==1520);
  servo360SetNeutral(2,1000); assert(servo360GetNeutral(2)==1520);
  servoWrite(2,180); servoWriteUs(2,2000); servoHome(2);
  assert(servoReadUs(2)==1520);
  servo360Write(2,100);
  servoHoldAll(); assert(servoReadUs(2)==1520);
  start=clockMs;
  servo360Write_time(2,-100,200);
  assert(clockMs-start==200 && servoReadUs(2)==1520);
  servo360Write(2,100); servo360Write_time(2,100,0);
  assert(clockMs-start==200 && servoReadUs(2)==1520);
  servoStartMove(0,100,500);
  servoDetachAll();
  assert(clockMs-start==220 && !servoAttached(0) && !servoAttached(1) && !servoAttached(2));
  assert(!servoMoving(0) && servoReadUs(2)==0);
  servoAttach(2,150); assert(servoRead(2)==150 && servoReadUs(2)==1833);
  servoDetach(2);
  servoDetachAll();
  std::puts("Servo API tests passed");
}
