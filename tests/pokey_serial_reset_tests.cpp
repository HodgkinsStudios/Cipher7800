#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
int main(){
 Pokey p;unsigned checks=0;
 // Every frame bit can be the last driven bit, including a low start/data bit.
 for(unsigned value:{0x00u,0xffu,0x55u,0xaau})for(unsigned bit=0;bit<10;++bit){
  p.reset();p.write(15,0x23);p.write(14,0x18);p.write(13,value);p.tick(24+56*bit);
  bool expected=bit==0?false:bit==9?true:((value>>(bit-1))&1u)!=0;
  assert(p.serialDataBit()==expected&&(p.read(14)&8));p.write(13,0xff);
  p.write(15,0);assert(p.serialDataBit()==expected&&!(p.read(14)&8));
  p.write(14,0);p.write(14,0x18);p.write(15,0x23);p.tick(2000);
  assert(p.serialDataBit()==expected&&!(p.read(14)&8)&&(p.read(14)&0x10));
  p.write(15,0xa3);assert(!p.serialDataBit());p.write(15,0x23);assert(p.serialDataBit()==expected);
  p.write(13,0xff);p.tick(2000);assert(p.serialDataBit()&&!(p.read(14)&8));++checks;
 }
 // Init with internal clock selected freezes the divided timers but preserves
 // the serial clock phase. A queued byte cannot transfer on the falling edge.
 p.reset();p.write(15,0x23);p.write(13,0xff);p.tick(24);assert(!p.serialDataBit());
 p.write(15,0x20);p.tick(200);p.write(15,0x23);p.write(13,0x00);p.write(14,0x18);
 p.tick(24);assert(!(p.read(14)&8)&&(p.read(14)&0x10));p.tick(28);assert((p.read(14)&8)&&!(p.read(14)&0x10));++checks;
 // Selecting mode 001 is not the full clock reset; mode 000 is.
 for(unsigned mode:{1u,0u}){
  p.reset();p.write(15,0x23);p.write(13,0xff);p.tick(24); // first rising edge
  p.write(15,uint8_t((mode<<4)|3));p.write(15,0x23);p.tick(28);
  assert(p.serialDataBit()==(mode==0));p.tick(28);assert(p.serialDataBit());++checks;
 }
 // A retained space prevents timer 1 resync after init, even with two-tone on.
 p.reset();p.write(15,0x23);p.write(13,0);p.tick(24);p.write(15,0);assert(!p.serialDataBit());
 p.write(15,0x0b);p.write(8,0x40);p.write(0,0);p.write(2,255);p.write(9,0);p.write(14,1);p.tick(8);assert(!(p.read(14)&1));
 p.write(14,0);p.write(14,1);p.tick(4);assert(!(p.read(14)&1));++checks;
 std::printf("PASS POKEY serial reset/output latch: %u cases\n",checks);
}
