#include "ESS_Motion2350Pro.h"
namespace {
MotorChannel wheels[4]={M1,M2,M3,M4};
bool ready=false;
int limit=255,trim[4]={};
uint32_t ramp=0;
int clip(int v,int lo,int hi){return v<lo?lo:v>hi?hi:v;}
int magnitude(int v){return v<0?-v:v;}
}
void mecanumBegin(MotorChannel fl,MotorChannel fr,MotorChannel rl,MotorChannel rr){
  MotorChannel next[]={fl,fr,rl,rr};
  for(int i=0;i<4;++i){if(next[i]>M4)return;for(int j=0;j<i;++j)if(next[i]==next[j])return;}
  motorStopAll();for(int i=0;i<4;++i)wheels[i]=next[i];
  setDrive4WD(fl,fr,rl,rr);setDriveLimit(limit);setDriveRamp(ramp);ready=true;
}
void mecanumDrive(int x,int y,int rotation){
  if(!ready)return;
  x=clip(x,-255,255);y=clip(y,-255,255);rotation=clip(rotation,-255,255);
  int p[]={y+x+rotation,y-x-rotation,y-x+rotation,y+x-rotation};
  int peak=255;for(int v:p)if(magnitude(v)>peak)peak=magnitude(v);
  for(int i=0;i<4;++i){
    int v=p[i]*255/peak;
    int adjusted=v==0?0:(v>0?1:-1)*clip(magnitude(v)+trim[wheels[i]],0,limit);
    setMotor(wheels[i],adjusted);
  }
}
void mecanumDrive_time(int x,int y,int rotation,int ms){
  if(!ready)return;
  if(ms>0){mecanumDrive(x,y,rotation);uint32_t start=static_cast<uint32_t>(millis());
    while(static_cast<uint32_t>(millis())-start<static_cast<uint32_t>(ms)){motionUpdate();if(!motionEnabled())break;delay(1);}}
  mecanumStop();
}
void mecanumForward(int s){mecanumDrive(0,clip(s,0,255),0);}
void mecanumBackward(int s){mecanumDrive(0,-clip(s,0,255),0);}
void mecanumLeft(int s){mecanumDrive(-clip(s,0,255),0,0);}
void mecanumRight(int s){mecanumDrive(clip(s,0,255),0,0);}
void mecanumRotateLeft(int s){mecanumDrive(0,0,-clip(s,0,255));}
void mecanumRotateRight(int s){mecanumDrive(0,0,clip(s,0,255));}
void mecanumDiagonal(int x,int y){mecanumDrive(x,y,0);}
void mecanumStop(){if(ready)motorStopAll();}
void mecanumBrake(){if(ready)motorBrakeAll();}
void mecanumSetLimit(int v){limit=clip(v,0,255);if(ready)setDriveLimit(limit);}
int mecanumGetLimit(){return limit;}
void mecanumSetTrim(MotorChannel m,int v){if(m<=M4)trim[m]=clip(v,-255,255);}
int mecanumGetTrim(MotorChannel m){return m<=M4?trim[m]:0;}
void mecanumResetTrim(){for(int& v:trim)v=0;}
void mecanumSetRamp(uint32_t ms){ramp=ms;if(ready)setDriveRamp(ms);}
uint32_t mecanumGetRamp(){return ramp;}
int mecanumWheelTarget(MotorChannel m){return ready&&m<=M4?motorTarget(m):0;}
void mecanumUpdate(){motionUpdate();}
bool mecanumActive(){if(!ready)return false;for(auto m:wheels)if(motorTarget(m)||motorOutput(m))return true;return false;}
