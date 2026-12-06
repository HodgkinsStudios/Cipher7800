// AUDF deadline timing (Altirra Hardware Reference Manual, ch. 5 pp. 108-109).
#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
static void clear(Pokey& p,unsigned mask){p.write(14,0);p.write(14,mask);}
static void waitIrq(Pokey& p,unsigned mask,unsigned delay){assert((p.read(14)&mask)==mask);p.tick(delay-1);assert((p.read(14)&mask)==mask);p.tick(1);assert(!(p.read(14)&mask));}
int main(){unsigned cases=0;
 // Two independently clocked fast low timers (timer 3 checked via linked
 // high IRQ separately; only timers 1,2,4 expose IRQ status).
 for(unsigned value:{1u,5u,255u})for(unsigned at:{2u,3u}){
  Pokey p;p.reset();p.write(15,0);p.write(8,0x40);p.write(9,0);p.tick(at);p.write(0,value);
  p.tick(4-at);clear(p,1);waitIrq(p,1,4+(at==2?value:0));++cases;
 }
 for(unsigned initial:{0u,5u,17u})for(unsigned atLate:{0u,1u}){
  Pokey p;p.reset();p.write(15,0);p.write(8,0x40);p.write(0,initial);p.write(9,0);p.tick(4);clear(p,1);
  const unsigned first=initial+8;unsigned deadline=first-2+atLate;
  p.tick(deadline-4);p.write(0,11);waitIrq(p,1,first-deadline);clear(p,1);
  waitIrq(p,1,4+(atLate?initial:11));clear(p,1);waitIrq(p,1,15);++cases;
 }
 // Linked fast low/high reload at T+9, deadline T+8. Test both pairs;
 // first high IRQ T+11 and next linked period AUDF16 + 7.
 for(unsigned pair:{0u,1u})for(unsigned at:{8u,9u})for(unsigned changed:{0u,1u}){
  Pokey p;p.reset();p.write(15,0);p.write(8,pair?0x28:0x50);p.write(9,0);p.tick(4);
  const unsigned mask=pair?4:2;clear(p,mask);p.tick(at-4);p.write(4*pair+2*changed,1);
  waitIrq(p,mask,11-at);clear(p,mask);waitIrq(p,mask,7+(at==8?(changed?256:1):0));++cases;
 }
 // Two-tone timer 1 resync at effective T+10 uses sample at T+9;
 // writes at T+8 affect the new period, at T+9 miss it.
 for(unsigned at:{8u,9u}){
  Pokey p;p.reset();p.write(15,0x0b);p.write(8,0x40);p.write(2,255);p.write(9,0);p.tick(4);clear(p,1);waitIrq(p,1,4);clear(p,1);
  p.tick(at-8);p.write(0,5);waitIrq(p,1,14-at+(at==8?5:0));++cases;
 }
 // Late write to a running divided timer is intentionally not asserted:
 // phase model for divided-counter reloads is outside this correction.
 std::printf("PASS POKEY AUDF reload timing: %u directed cases\n",cases);
}
