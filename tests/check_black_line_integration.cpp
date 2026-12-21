#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>
#include <cstdint>

namespace {
uint32_t clockMs=0, start=0, lineAt=0, emergencyAt=0;
bool lineScheduled=false, emergencyScheduled=false, rightSide=false;
int white[2]={2500,3500}, black[2]={1650,2650};
int applied[4]={}, peak[4]={};
int nonzero=0;
void beginScenario() {
  start=clockMs; lineScheduled=emergencyScheduled=false; rightSide=false;
  nonzero=0; for(int &p:peak)p=0;
}
void stopped() {
  for(int i=0;i<2;++i) {
    auto m=static_cast<MotorChannel>(i);
    assert(applied[i]==0 && motorTarget(m)==0 && !motorIsRamping(m));
  }
}
}
unsigned long millis(){return clockMs;}
void delay(unsigned long ms){clockMs+=static_cast<uint32_t>(ms);}
void pinMode(int,int){}
int digitalRead(int){return emergencyScheduled && clockMs-start>=emergencyAt ? LOW:HIGH;}
int analogRead(int pin){
  const int i=pin-26; assert(i==0||i==1);
  return lineScheduled && clockMs-start>=lineAt && i==(rightSide?1:0) ? black[i]:white[i];
}
void analogReadResolution(int){}
void writeMotor(int channel,int power){
  applied[channel]=power;
  if(power!=0) ++nonzero;
  if(power>peak[channel])peak[channel]=power;
}
void servoHoldAll(){}
void servoDetachAll(){}
void servoUpdate(){}
void vinUpdate(){}
bool batteryReadingValid(){return true;}
int batteryState(){return 0;}
bool batteryIsLow(){return false;}
bool batteryIsCritical(){return false;}

int main(){
  setDrive2WD(M1,M2); setDriveTrim(-5,10);
  beginScenario(); assert(!moveUntilBlack(100,100)); assert(nonzero==0); stopped();
  lineSetThreshold(2075,3075);
  beginScenario(); assert(!moveUntilBlack(100,100,0)); assert(nonzero==0);
  beginScenario(); lineScheduled=true; lineAt=0;
  assert(moveUntilBlack(100,100)); assert(nonzero==0); stopped();
  beginScenario(); lineScheduled=true; lineAt=10;
  assert(moveUntilBlack(100,120)); assert(clockMs-start==10);
  assert(peak[0]==95 && peak[1]==130); stopped();
  beginScenario(); lineScheduled=true; lineAt=5; rightSide=true;
  assert(moveUntilBlack(100,100,30)); stopped();
  beginScenario(); assert(!moveUntilBlack(100,100,12));
  assert(clockMs-start==12); stopped();
  beginScenario(); assert(!moveUntilBlack(100,100));
  assert(clockMs-start==3000); stopped();
  lineSetThreshold(-1,3075);
  beginScenario(); assert(!moveUntilBlack(100,100)); assert(nonzero==0);
  lineSetThreshold(2075,3075);
  setDriveRamp(100); beginScenario(); lineScheduled=true; lineAt=20;
  assert(moveUntilBlack(100,100)); assert(peak[0]>0 && peak[0]<95); stopped();
  motorUpdate(); stopped(); setDriveRamp(0);
  emergencySetButton(21); emergencyEnable(true);
  beginScenario(); lineScheduled=true; emergencyScheduled=true; lineAt=emergencyAt=10;
  assert(!moveUntilBlack(100,100)); assert(emergencyActive()&&!motionEnabled()); stopped();
  beginScenario(); assert(emergencyReset()); motionEnable(true); emergencyEnable(false);
  motionSetTimeout(10); beginScenario();
  assert(!moveUntilBlack(100,100,50)); assert(motionTimedOut()); stopped();
  motionClearTimeout(); motionEnable(true); motionSetTimeout(0);
  clockMs=UINT32_MAX-4; beginScenario(); lineScheduled=true; lineAt=10;
  assert(moveUntilBlack(100,100,50)); assert(clockMs-start==10); stopped();
  std::puts("Black line integrated regression passed");
}
