#pragma once
#include "Impact.h"

// Bits 0..3 = top, bottom, right, left. Disable EVERY unpopulated circuit.
// Set to 0 on Rev A/B. Change these levels after testing the assembled ring.
constexpr uint8_t PIEZO_MASK = 0x0F;
constexpr uint16_t TRIP[4] = {140,140,140,140};
struct DiscFrame { uint16_t value[4]; };

struct Piezo {
  float idle[4]={};
  uint16_t peak[4]={}, recent[4]={};
  uint16_t warm=0;
  uint8_t valid=0, last=0;
  uint32_t since=0;
  void reset(){
    last=0;
    for(int i=0;i<4;i++) peak[i]=recent[i]=0;
  }
  uint8_t sample(const DiscFrame &s,bool live,uint32_t now) {
    uint8_t mask=0;
    for(int i=0;i<4;i++){
      if(!(PIEZO_MASK & (1<<i)))continue;
      int v=s.value[i];
      if(warm<256){
        idle[i]+=(v-idle[i])/(warm+1);
        if(warm==255 && idle[i]>1100 && idle[i]<3000)valid|=1<<i;
        continue;
      }
      int delta=v-int(idle[i]);
      int level=delta<0?-delta:delta;
      if(!(valid&(1<<i)))continue;
      if(!live || level<TRIP[i])idle[i]+=delta/128.f;
      if(!live)continue;
      if(level>peak[i])peak[i]=level;
      if(level>recent[i])recent[i]=level;
      if(level>=TRIP[i])mask|=1<<i;
    }
    if(warm<256)++warm;
    if(mask){
      if(!last || now-since>=400)last=mask;
      else last|=mask;
      since=now;
    }
    return mask;
  }
  void encode(uint8_t *d,const Impact &imu,const Impact &disc) const {
    d[0]=0xc3;d[1]=valid;d[2]=last;d[3]=PIEZO_MASK;
    d[4]=imu.hits;d[5]=imu.hits>>8;d[6]=disc.hits;d[7]=disc.hits>>8;
    for(int i=0;i<4;i++){
      d[8+i*2]=peak[i];d[9+i*2]=peak[i]>>8;
      d[16+i]=recent[i]/16;
    }
  }
};

// Feed both detector streams into one time window. Never sum their scores.
inline void resolveImpacts(Impact &imu,Impact &disc,Impact &combined,
                           uint32_t now,bool pass,bool crossing,bool live){
  if(!imu.online && !disc.pending)combined.pending=false;
  imu.resolve(now,pass,crossing,live);
  disc.resolve(now,pass,crossing,live);
  combined.resolve(now,pass,crossing,live);
}
