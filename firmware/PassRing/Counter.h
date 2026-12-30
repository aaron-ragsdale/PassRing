#pragma once
#include <stdint.h>
#include "Impact.h"

// All timing is unsigned so short intervals survive millis() rollover.
struct Counter {
  enum Phase : uint8_t { Off, Align, Ready, Running, Held, Paused, Fault };
  Phase phase = Off;
  uint8_t blocked=0, last=0, misses[6]={}, candidate=0;
  uint32_t count=0, elapsed=0, lastAt=0, stamp=0, clearSince=0, entered=0;
  bool clear=false, crossing=false, started=false;
  bool live() const { return phase==Running || phase==Held; }
  void reset() {
    count=elapsed=lastAt=last=0;
    crossing=started=false;
    if (phase!=Off && phase!=Fault) phase=Align;
    clear=false;
  }
  void command(uint8_t c) {
    if(c==1 && (phase==Ready || phase==Paused) && !blocked && clear) {
      started=true; phase=Running;
    } else if(c==2 && live()) {
      crossing=false; phase=Align; clear=false;
    } else if(c==3) reset();
  }
  void frame(uint32_t now,uint8_t raw) {
    uint32_t dt=now-stamp;
    stamp=now;
    if(!phase || phase==Fault) return;
    if(live()) elapsed+=dt;
    blocked=0;
    for(unsigned i=0;i<6;i++) {
      if(!(raw&(1u<<i))) misses[i]=0;
      else if(misses[i]<2) ++misses[i];
      if(misses[i]>=2) blocked|=1u<<i;
    }
    if(raw) clear=false;
    else if(!clear){clear=true; clearSince=now;}
    uint32_t quiet=clear ? now-clearSince : 0;
    if(!live()) {
      if(raw) phase=Align;
      else if(quiet>=500) phase=started ? Paused : Ready;
      return;
    }
    if(crossing && now-entered>=450) {phase=Held;crossing=false;}
    if(phase==Held) {if(quiet>=150) phase=Running;return;}
    if(blocked) {
      if(!crossing){entered=now;candidate=0;crossing=true;}
      candidate|=blocked;
    }
    if(crossing && quiet>=45) {
      ++count; last=candidate; lastAt=elapsed; crossing=false;
    }
  }
  void encode(uint8_t *out,uint8_t raw,uint16_t scanUs,const Impact &imu) const {
    out[0]=2;out[1]=phase;out[2]=raw|(imu.online?128:0);out[3]=last;
    for(int i=0;i<4;i++){
      out[4+i]=count>>(8*i);out[8+i]=elapsed>>(8*i);out[12+i]=lastAt>>(8*i);
    }
    out[16]=scanUs>=25500?255:scanUs/100;
    out[17]=imu.peak>=25.5f?255:uint8_t(imu.peak*10);
    out[18]=imu.hits;out[19]=imu.hits>>8;
  }
};
