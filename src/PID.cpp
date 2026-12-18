#include "ESS_Motion2350Pro.h"
#include <cmath>
namespace {
struct Controller {
  bool ready=false, sampled=false, reverse=false;
  float kp=0,ki=0,kd=0,target=0,out=0,error=0,integral=0;
  float lo=-255,hi=255,ilo=-255,ihi=255;
  uint32_t interval=20,last=0;
};
Controller slots[8];
Controller* slot(int n){return n>=0&&n<8&&slots[n].ready?&slots[n]:nullptr;}
bool finite(float x){return std::isfinite(x);}
float clip(double x,float lo,float hi){return x<lo?lo:x>hi?hi:static_cast<float>(x);}
bool gains(float p,float i,float d){return finite(p)&&finite(i)&&finite(d)&&p>=0&&i>=0&&d>=0;}
}
void pidBegin(int n,float p,float i,float d){
  if(n<0||n>=8||!gains(p,i,d))return;
  slots[n]=Controller{};slots[n].ready=true;pidSetGains(n,p,i,d);
}
void pidReset(int n){auto s=slot(n);if(s){s->sampled=false;s->error=0;s->integral=0;s->out=clip(0,s->lo,s->hi);}}
void pidSetGains(int n,float p,float i,float d){auto s=slot(n);if(s&&gains(p,i,d)){s->kp=p;s->ki=i;s->kd=d;pidReset(n);}}
float pidKp(int n){auto s=slot(n);return s?s->kp:0;}
float pidKi(int n){auto s=slot(n);return s?s->ki:0;}
float pidKd(int n){auto s=slot(n);return s?s->kd:0;}
void pidSetTarget(int n,float v){auto s=slot(n);if(s&&finite(v)){s->target=v;pidReset(n);}}
float pidTarget(int n){auto s=slot(n);return s?s->target:0;}
void pidSetLimits(int n,float lo,float hi){auto s=slot(n);if(s&&finite(lo)&&finite(hi)&&lo<=0&&hi>=0){s->lo=lo;s->hi=hi;s->out=clip(s->out,lo,hi);}}
void pidSetIntegralLimits(int n,float lo,float hi){auto s=slot(n);if(s&&finite(lo)&&finite(hi)&&lo<=0&&hi>=0){s->ilo=lo;s->ihi=hi;s->integral=clip(s->integral,lo,hi);}}
void pidSetInterval(int n,uint32_t ms){auto s=slot(n);if(s&&ms>0&&ms<=60000){s->interval=ms;s->sampled=false;}}
uint32_t pidGetInterval(int n){auto s=slot(n);return s?s->interval:0;}
void pidSetReverse(int n,bool on){auto s=slot(n);if(s&&s->reverse!=on){s->reverse=on;pidReset(n);}}
bool pidReverse(int n){auto s=slot(n);return s&&s->reverse;}
float pidStep(int n,float measured){
  auto s=slot(n);if(!s)return 0;
  if(!finite(measured)){pidReset(n);return 0;}
  uint32_t now=static_cast<uint32_t>(millis()),elapsed=now-s->last;
  if(s->sampled&&elapsed<s->interval)return s->out;
  double e=(static_cast<double>(s->target)-measured)*(s->reverse?-1:1);
  double dt=elapsed/1000.0;
  double derivative=s->sampled?(e-s->error)/dt:0;
  if(s->sampled)s->integral=clip(s->integral+static_cast<double>(s->ki)*e*dt,s->ilo,s->ihi);
  s->out=clip(s->kp*e+s->integral+s->kd*derivative,s->lo,s->hi);
  s->error=clip(e,-3.402823466e38f,3.402823466e38f);
  s->last=now;s->sampled=true;return s->out;
}
float pidOutput(int n){auto s=slot(n);return s?s->out:0;}
float pidError(int n){auto s=slot(n);return s?s->error:0;}
float pidIntegral(int n){auto s=slot(n);return s?s->integral:0;}
