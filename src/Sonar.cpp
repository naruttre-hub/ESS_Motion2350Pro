#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <cmath>
namespace {
int trig=-1,echo=-1;
uint32_t timeout=30000,last=0;
float soundSpeed=343,lastCm=-1;
bool valid=false,attempted=false;
bool freePin(int p){return p>=0&&p<8&&!servoAttached(p)&&ess_detail::canClaimPin(p,ess_detail::PinOwner::Sonar);}
}
void sonarBegin(int t,int e){
  if(t==trig&&e==echo&&trig>=0)return;
  if(t==e||!freePin(t)||!freePin(e))return;
  const int next[]={t,e};
  if(!ess_detail::claimPins(next,2,ess_detail::PinOwner::Sonar))return;
  if(trig>=0){
    digitalWrite(trig,LOW);pinMode(trig,INPUT);pinMode(echo,INPUT);
    if(trig!=t&&trig!=e)ess_detail::releasePin(trig,ess_detail::PinOwner::Sonar);
    if(echo!=t&&echo!=e)ess_detail::releasePin(echo,ess_detail::PinOwner::Sonar);
  }
  trig=t;echo=e;digitalWrite(trig,LOW);pinMode(trig,OUTPUT);pinMode(echo,INPUT);
  valid=false;attempted=false;lastCm=-1;
}
void sonarSetTimeout(uint32_t us){if(us>=100&&us<=60000)timeout=us;}
uint32_t sonarGetTimeout(){return timeout;}
uint32_t sonarPulseUs(){
  if(trig<0)return 0;
  // Never perform a blocking echo wait while any DC motor has a target.
  for(int i=0;i<4;++i)if(motorTarget(static_cast<MotorChannel>(i))||motorOutput(static_cast<MotorChannel>(i))){valid=false;lastCm=-1;return 0;}
  safetyPoll();
  if(attempted){
    while(static_cast<uint32_t>(millis())-last<60){safetyPoll();delay(1);}
  }
  digitalWrite(trig,LOW);delayMicroseconds(2);digitalWrite(trig,HIGH);delayMicroseconds(10);digitalWrite(trig,LOW);
  uint32_t us=pulseIn(echo,HIGH,timeout);
  last=static_cast<uint32_t>(millis());attempted=true;valid=us>0&&us<=timeout;
  lastCm=valid?us*soundSpeed/20000.0f:-1;
  safetyPoll();return valid?us:0;
}
float sonarCm(){sonarPulseUs();return valid?lastCm:-1;}
float sonarMm(){float v=sonarCm();return v<0?-1:v*10;}
float sonarMedianCm(int count){
  if(count<1)return -1;
  if(count>9)count=9;
  float values[9];
  for(int i=0;i<count;++i){
    float v=sonarCm();if(v<0)return -1;
    int j=i;while(j>0&&values[j-1]>v){values[j]=values[j-1];--j;}values[j]=v;
  }
  return count%2?values[count/2]:(values[count/2-1]+values[count/2])/2;
}
bool sonarValid(){return valid;}
float sonarLastCm(){return valid?lastCm:-1;}
uint32_t sonarAgeMs(){return attempted?static_cast<uint32_t>(millis())-last:UINT32_MAX;}
void sonarSetSoundSpeed(float v){if(std::isfinite(v)&&v>=300&&v<=380){soundSpeed=v;valid=false;lastCm=-1;}}
float sonarSoundSpeed(){return soundSpeed;}
