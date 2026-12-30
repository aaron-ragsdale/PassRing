#pragma once
#include <stdint.h>
#include <math.h>

struct Impact {
  // Tune on the assembled frame. Measure acceleration relative to slow gravity.
  static constexpr float threshold=1.5f;
  float base[3]={}, peak=0;
  uint16_t hits=0;
  uint32_t onset=0, spike=0, pass=0;
  bool primed=false, pending=false, ringing=false, recentPass=false, online=false;
  void stop(){pending=ringing=recentPass=false;}
  void lost(){primed=online=pending=false;}
  bool sample(uint32_t now,const int16_t *xyz,bool live){
    online=true;
    float energy=0;
    for(int i=0;i<3;i++){
      float g=xyz[i]/2048.f;
      if(!primed)base[i]=g;
      float d=g-base[i];
      energy+=d*d;
      base[i]+=0.02f*d;
    }
    primed=true;
    if(!live)return false;
    float a=sqrtf(energy);
    if(a>peak)peak=a;
    if(a<threshold)return false;
    trigger(now);
    return true;
  }
  void trigger(uint32_t now){
    if(!pending && (!ringing || now-spike>=400) && (!recentPass || now-pass>=250)){
      pending=true;onset=now;
    }
    spike=now;ringing=true;
  }
  void resolve(uint32_t now,bool made,bool crossing,bool live){
    if(!live){stop();return;}
    if(ringing && now-spike>=400)ringing=false;
    if(recentPass && now-pass>=250)recentPass=false;
    if(made){pending=false;recentPass=true;pass=now;}
    if(pending && !crossing && now-onset>=250){
      pending=false;
      if(hits<65535)++hits;
    }
  }
};
