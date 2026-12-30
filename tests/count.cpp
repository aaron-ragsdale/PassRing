#include "../firmware/PassRing/Transit.h"
#include <initializer_list>
#include "../firmware/PassRing/Piezo.h"
#include <cassert>
#include "../firmware/PassRing/Counter.h"
int main(){
  Counter c;
  c.command(1);assert(!c.live());
  c.phase=Counter::Align;
  c.frame(0,1);c.frame(8,1);c.frame(500,1);c.command(1);assert(!c.live());
  c.frame(510,0);c.frame(1010,0);c.command(1);assert(c.live());
  c.frame(1020,1);c.frame(1030,0);c.frame(1100,0);assert(!c.count);
  c.frame(1110,1);c.frame(1120,3);c.frame(1130,2);c.frame(1140,0);
  c.frame(1150,4);c.frame(1160,4);c.frame(1170,0);c.frame(1220,0);
  assert(c.count==1&&c.last==7);
  c.frame(1230,2);c.frame(1240,2);c.frame(1760,2);
  assert(c.phase==Counter::Held);
  c.frame(1770,0);c.frame(1930,0);assert(c.count==1&&c.phase==Counter::Running);
  c.command(2);auto elapsed=c.elapsed;c.frame(2000,0);c.frame(2600,0);
  assert(c.elapsed==elapsed&&c.phase==Counter::Paused);
  c.command(1);c.frame(2610,32);c.frame(2620,32);c.frame(2630,0);c.frame(2690,0);
  assert(c.count==2&&c.last==32);
  uint8_t buf[20];c.encode(buf,0,7200,Impact{});assert(buf[0]==2&&buf[4]==2&&buf[3]==32&&buf[16]==72&&buf[17]==0);
  c.command(3);assert(!c.count&&!c.live()&&!c.elapsed);
  c.frame(0xfffffc00,0);c.frame(0xffffffc0,0);c.command(1);
  c.frame(0xffffffd0,8);c.frame(0xffffffe0,8);c.frame(1,0);c.frame(60,0);
  assert(c.count==1&&c.elapsed==124);

  Impact m;
  int16_t rest[]={0,0,2048},hit[]={4096,0,2048};
  m.sample(0,rest,false);
  m.sample(20,hit,false);assert(!m.pending);
  m.sample(100,hit,true);m.sample(220,hit,true);
  m.resolve(349,false,false,true);assert(!m.hits);
  m.resolve(350,false,false,true);assert(m.hits==1);
  m.sample(370,hit,true);assert(!m.pending);
  m.sample(900,hit,true);m.resolve(1160,false,true,true);
  m.resolve(1200,true,false,true);assert(!m.pending&&m.hits==1);
  m.sample(1300,hit,true);assert(!m.pending);
  m.sample(1800,hit,true);assert(m.pending);m.lost();
  m.resolve(2100,false,false,true);assert(!m.online&&m.hits==1);
  m.sample(2300,rest,true);m.sample(2400,hit,true);
  m.resolve(2410,false,false,false);assert(!m.pending);
  m.sample(0xffffff90,hit,true);m.resolve(150,false,false,true);
  assert(m.hits==2);c.encode(buf,3,8000,m);
  assert(buf[2]==131&&buf[18]==2&&buf[19]==0&&buf[17]>15);

  Piezo p; Impact a,b,total;
  DiscFrame baseline={{1900,1850,1920,0}};
  for(int i=0;i<256;i++) assert(!p.sample(baseline,false,0));
  assert(p.valid==7);
  DiscFrame strike={{2250,1500,1950,4000}};
  assert(p.sample(strike,true,500)==3);
  assert(p.peak[0]==350&&p.peak[1]==350&&p.peak[3]==0);
  a.online=true;a.trigger(500);total.trigger(500);b.trigger(512);total.trigger(512);
  resolveImpacts(a,b,total,770,false,false,true);
  assert(a.hits==1&&b.hits==1&&total.hits==1);
  a.lost();b.trigger(1100);total.trigger(1100);
  resolveImpacts(a,b,total,1360,false,true,true);
  resolveImpacts(a,b,total,1400,true,false,true);
  assert(total.hits==1&&b.hits==1);
  b.trigger(2000);total.trigger(2000);
  resolveImpacts(a,b,total,2250,false,false,true);
  assert(total.hits==2&&b.hits==2);
  p.encode(buf,a,b);assert(buf[0]==195&&buf[1]==7&&buf[2]==3&&buf[6]==2&&buf[9]==1);
  p.reset();assert(!p.last&&!p.peak[0]&&p.valid==7);

  // Sequential scan, differently sized chords and micros() rollover.
  for(uint32_t base : {0u,0xffff8000u}){
    Transit t; Counter game;game.phase=Counter::Running;
    for(uint32_t k=0;k<20;k++){
      uint8_t raw=0;
      for(int i=0;i<6;i++){
        bool dark=(i==1&&k>=2&&k<=5)||(i==4&&k>=5&&k<=6);
        if(dark)raw|=1<<i;
        t.beam[i].sample(base+8000*k+i*1000,dark);
      }
      game.frame(k*8,raw);
    }
    assert(game.count==1&&game.last==18);
    t.finish(game.last);
    assert(t.quality==Transit::Valid&&t.duration==19000&&t.uncertainty==8000);
    t.encode(buf,game.count,game.lastAt);
    assert(buf[0]==209&&buf[1]==1&&buf[4]==1&&buf[12]==(19000&255));
    t.finish(2);assert(t.quality==Transit::Missing&&!t.duration);
    t.beam[4].center=t.beam[1].center+4000;
    t.finish(18);assert(t.quality==Transit::TooClose);
    t.beam[4].center=t.beam[1].center-25000;
    t.finish(18);assert(t.quality==Transit::Valid&&t.duration==25000);
    t.beam[4].sample(base+170000,true);t.beam[4].sample(base+178000,true);
    t.beam[4].sample(base+186000,false);
    t.finish(18);assert(t.quality==Transit::Ambiguous);
    t.clearEdges();assert(!t.beam[4].seen);
  }
}
