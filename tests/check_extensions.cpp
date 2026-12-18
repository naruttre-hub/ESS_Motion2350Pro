#include "ESS_Motion2350Pro.h"
#include "LineInternal.h"
#include <cassert>
#include <cmath>
#include <cstdio>
uint32_t clockMs=0;
int powers[4]={},mask=1;float err=-1;bool enabled=true,configured=true;
unsigned long echoUs=1000;
unsigned long millis(){return clockMs;}
void delay(unsigned long ms){clockMs+=ms;}
void delayMicroseconds(unsigned int){}
void pinMode(int,int){}
void digitalWrite(int,int){}
unsigned long pulseIn(int,int,unsigned long){return echoUs;}
bool servoAttached(int){return false;}
void safetyPoll(){}
bool motionEnabled(){return enabled;}
void motionUpdate(){}
void setMotor(MotorChannel m,int p){powers[m]=p;}
int motorTarget(MotorChannel m){return powers[m];}
int motorOutput(MotorChannel m){return powers[m];}
void motorStopAll(){for(int& p:powers)p=0;}
void motorBrakeAll(){motorStopAll();}
void stopMotors(){motorStopAll();}
void drive(int l,int r){powers[0]=l;powers[1]=r;}
void setDrive4WD(MotorChannel,MotorChannel,MotorChannel,MotorChannel){}
void setDriveLimit(int){}
void setDriveRamp(uint32_t){}
bool ess_detail::lineSnapshot(int& m,float& e){m=mask;e=err;return configured;}
int main(){
  pidBegin(0,2,1,0);pidSetTarget(0,10);
  assert(pidStep(0,5)==10);delay(100);assert(std::fabs(pidStep(0,5)-10.5f)<0.01);
  pidSetLimits(0,-5,5);assert(pidStep(0,5)==5);
  pidSetReverse(0,true);assert(pidStep(0,5)==-5);
  assert(pidStep(0,NAN)==0);
  lineTrackBegin();lineTrackStep();assert(powers[0]==50&&powers[1]==150);
  mask=0;lineTrackStep();assert(lineTrackLost()&&powers[0]==0);
  mask=2;lineTrackStep();assert(powers[0]==0);
  lineTrackBegin();err=1;lineTrackStep();assert(powers[0]==150&&powers[1]==50);
  mask=3;lineTrackStep();assert(powers[0]==0);
  sonarBegin(0,1);assert(std::fabs(sonarCm()-17.15f)<0.01&&sonarValid());
  echoUs=0;assert(sonarCm()==-1&&!sonarValid());
  echoUs=1000;assert(std::fabs(sonarMedianCm(3)-17.15f)<0.01);
  mecanumBegin(M1,M2,M3,M4);mecanumRight(100);
  assert(powers[0]==100&&powers[1]==-100&&powers[2]==-100&&powers[3]==100);
  assert(sonarCm()==-1);mecanumStop();
  mecanumRotateRight(100);assert(powers[0]==100&&powers[1]==-100&&powers[2]==100&&powers[3]==-100);
  mecanumDrive(255,255,255);assert(powers[0]==255);
  mecanumDrive_time(0,100,0,20);assert(!mecanumActive());
  std::puts("Extension tests passed");
}
