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
  uint8_t buf[18];c.encode(buf,0,7200);assert(buf[0]==1&&buf[4]==2&&buf[3]==32&&buf[16]==32&&buf[17]==28);
  c.command(3);assert(!c.count&&!c.live()&&!c.elapsed);
  c.frame(0xfffffc00,0);c.frame(0xffffffc0,0);c.command(1);
  c.frame(0xffffffd0,8);c.frame(0xffffffe0,8);c.frame(1,0);c.frame(60,0);
  assert(c.count==1&&c.elapsed==124);
}
