#include "core/Pokey.hpp"
#include <cassert>
#include <iostream>
using cipher7800::Pokey;
int main(){
 Pokey p; p.reset();assert(p.read(14)==0xf7&&!p.irqActive()&&p.serialDataBit());p.write(14,8);assert(p.irqActive());p.write(14,0);assert(!p.irqActive()&&p.read(14)==0xf7);
 unsigned cases=0;
 // Timers 2/4, both clock rates, all supported internal clock modes.
 for(unsigned mode:{2u,4u,6u,7u})for(unsigned slow:{0u,1u}){
  p.reset();p.write(8,slow);p.write(15,uint8_t((mode<<4)|3));p.write(14,0x18);assert(p.irqActive());
  p.write(13,0x00);p.write(13,0xa5); // pre-transfer overwrite
  unsigned first=slow?83:24,period=slow?114:28;
  p.tick(first-1);assert(p.serialDataBit()&&(p.read(14)&8)==0);p.tick(1);
  assert(!p.serialDataBit()&&(p.read(14)&8)&&!(p.read(14)&0x10));
  p.write(14,8);assert(!p.irqActive());p.write(14,0x18);assert(!p.irqActive());
  p.write(13,0x96);
  for(unsigned bit=0;bit<8;++bit){p.tick(period);assert(p.serialDataBit()==(bit?bool((0xa5>>(bit-1))&1):false));p.tick(period);assert(p.serialDataBit()==bool((0xa5>>bit)&1));}
  p.tick(2*period);assert(p.serialDataBit()); // stop
  p.tick(2*period);assert(!p.serialDataBit()&&(p.read(14)&8)&&!(p.read(14)&0x10)); // continuous second start
  for(unsigned bit=0;bit<8;++bit){p.tick(2*period);assert(p.serialDataBit()==bool((0x96>>bit)&1));}
  p.tick(2*period);assert(p.serialDataBit()&&(p.read(14)&8));p.tick(2*period);assert(p.serialDataBit()&&!(p.read(14)&8));++cases;
 }
 for(unsigned mode:{0u,1u,3u,5u}){p.reset();p.write(15,uint8_t((mode<<4)|3));p.write(14,0x18);p.write(13,0xff);p.tick(10000);assert(p.serialDataBit()&&!(p.read(14)&8)&&(p.read(14)&0x10));++cases;}
 // Init cancels in-flight bytes; break overrides the raw data level.
 p.reset();p.write(15,0x23);p.write(13,0x55);p.tick(24);assert(!p.serialDataBit());p.write(15,0);assert(!p.serialDataBit()&&!(p.read(14)&8));p.write(13,0);p.write(15,0xa3);assert(!p.serialDataBit());p.write(15,0x23);p.tick(2000);assert(!p.serialDataBit()&&!(p.read(14)&8));++cases;
 // Async idle resets pair 3/4 but not pair 1/2, including joined and fast modes.
 for(unsigned ctl:{0u,1u,8u,0x20u,0x28u}){p.reset();p.write(8,ctl);p.write(15,0x13);p.write(14,7);p.write(7,0xa5);int amp=p.mixedAmplitude();p.tick(10000);assert((p.read(14)&3)==0&&(p.read(14)&4)&&p.mixedAmplitude()==amp);p.write(15,3);p.tick(10000);assert(!(p.read(14)&4));++cases;}
 std::cout<<"PASS POKEY serial transmit/idle IRQ, holding overwrite, 8N1 continuous frames, clock modes, init, break and async timer gating: "<<cases<<" cases\n";
}
