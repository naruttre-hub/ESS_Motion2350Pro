#include "ESS_Motion2350Pro.h"
#include "LineInternal.h"
#include <cmath>
namespace {
int speed=100,limit=255,recovery=0;
float kp=50,kd=0,lastError=0;
uint32_t lostTimeout=0,lostSince=0,last=0;
bool tracking=false,lost=false,history=false;
int clampPower(double v){return v<0?0:v>limit?limit:static_cast<int>(v+0.5);}
}
void lineTrackReset(){lost=false;history=false;lastError=0;lostSince=last=0;}
void lineTrackBegin(){stopMotors();lineTrackReset();tracking=true;}
void lineTrackSetSpeed(int v){speed=v<0?0:v>255?255:v;}
int lineTrackGetSpeed(){return speed;}
void lineTrackSetGains(float p,float d){if(std::isfinite(p)&&std::isfinite(d)&&p>=0&&d>=0){kp=p;kd=d;history=false;}}
void lineTrackSetLimit(int v){limit=v<0?0:v>255?255:v;stopMotors();}
int lineTrackGetLimit(){return limit;}
void lineTrackStop(){tracking=false;stopMotors();}
bool lineTrackLost(){return lost;}
uint32_t lineTrackLostMs(){return lost?static_cast<uint32_t>(millis())-lostSince:0;}
void lineTrackSetLostTimeout(uint32_t ms){lostTimeout=ms;}
uint32_t lineTrackGetLostTimeout(){return lostTimeout;}
void lineTrackSetRecovery(int mode){if(mode>=0&&mode<=1)recovery=mode;}
int lineTrackGetRecovery(){return recovery;}
float lineTrackLastError(){return lastError;}
void lineTrackStep(){
  safetyPoll();
  if(!tracking||!motionEnabled()){lineTrackStop();return;}
  int mask;float e;
  if(!ess_detail::lineSnapshot(mask,e)){lineTrackStop();return;}
  uint32_t now=static_cast<uint32_t>(millis());
  if(mask==3){lineTrackStop();return;}
  if(mask==0){
    if(!lost){lost=true;lostSince=now;}
    if(!lostTimeout||now-lostSince>=lostTimeout){lineTrackStop();return;}
    if(recovery==1&&history&&lastError!=0){
      int p=clampPower(speed/2);
      drive(lastError>0?p:-p,lastError>0?-p:p);
    }else stopMotors();
    return;
  }
  uint32_t elapsed=now-last;
  double derivative=history&&!lost&&elapsed?static_cast<double>(e-lastError)*1000/elapsed:0;
  lost=false;history=true;last=now;lastError=e;
  if(speed==0||limit==0){stopMotors();return;}
  double correction=static_cast<double>(kp)*e+static_cast<double>(kd)*derivative;
  drive(clampPower(speed+correction),clampPower(speed-correction));
}
