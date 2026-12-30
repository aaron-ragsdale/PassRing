#pragma once
#include <stdint.h>

// One time bracket per edge. Each channel is polled at its own time.
struct Transit {
  struct Beam {
    uint32_t prev=0,start=0,lead=0,center=0,error=0;
    bool seen=false,inside=false,confirmed=false,complete=false,ambiguous=false;
    void sample(uint32_t t,bool blocked){
      if(blocked && !inside){
        inside=true;confirmed=false;start=prev;lead=t-prev;
        if(!seen)ambiguous=true;
      }else if(blocked)confirmed=true;
      else if(inside){
        inside=false;
        if(confirmed){
          if(complete)ambiguous=true;
          complete=true;
          // Midpoint between bracketed entry and exit, modulo micros() rollover.
          center=start+((prev-start)*2+lead+(t-prev))/4;
          error=(lead+(t-prev)+3)/4;
        }
      }
      prev=t;seen=true;
    }
  } beam[6];
  enum Quality : uint8_t { None, Valid, Missing, Ambiguous, TooClose };
  Quality quality=None;
  uint32_t duration=0,uncertainty=0;
  void clearEdges(){for(auto &b:beam)b=Beam{};}
  void finish(uint8_t mask){
    quality=Missing;duration=uncertainty=0;
    // Bound each plane's crossing time by intersecting its beam intervals.
    int32_t low[2]={-1000000,-1000000},high[2]={1000000,1000000};
    bool found[2]={false,false};
    for(int i=0;i<6;i++)if(mask&(1u<<i)){
      const Beam &b=beam[i];
      if(!b.complete || b.ambiguous){quality=Ambiguous;return;}
      int p=i/3;
      found[p]=true;
      int32_t radius=int32_t(b.error);
      // Use a common origin even though the channels are sampled in sequence.
      int32_t mid=int32_t(b.center-beam[0].prev);
      if(mid-radius>low[p])low[p]=mid-radius;
      if(mid+radius<high[p])high[p]=mid+radius;
    }
    if(!found[0]||!found[1])return;
    if(low[0]>high[0]||low[1]>high[1]){quality=Ambiguous;return;}
    int32_t delta=(low[1]+high[1]-low[0]-high[0])/2;
    duration=uint32_t(delta<0?-delta:delta);
    uncertainty=(high[1]-low[1]+high[0]-low[0]+1)/2;
    quality=duration<=2*uncertainty?TooClose:Valid;
  }
  void encode(uint8_t *data,uint32_t count,uint32_t at) const {
    data[0]=0xd1;data[1]=quality;data[2]=data[3]=0;
    for(int i=0;i<4;i++){
      data[4+i]=count>>(8*i);data[8+i]=at>>(8*i);
      data[12+i]=duration>>(8*i);data[16+i]=uncertainty>>(8*i);
    }
  }
};
