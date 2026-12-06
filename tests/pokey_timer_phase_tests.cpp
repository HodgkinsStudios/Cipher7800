// CP41: documented POKEY timer reset and linked/divided clock intervals.
// Altirra Hardware Reference Manual chapter 5, sections 5.2/5.3.
#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
int main(){
 // STIMER reload takes four clocks; fast first IRQ is AUDF+8.
 for(unsigned n:{0u,1u,17u,255u}){
  Pokey p;p.reset();p.write(15,0);p.write(0,n);p.write(8,0x40);p.write(9,0);
  p.tick(4);p.write(14,1);p.tick(n+3);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf6);
  p.write(14,0);p.write(14,1);p.tick(n+3);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf6);
 }
 // First divided pulse after init release and steady period are distinct.
 for(unsigned base:{28u,114u}){
  Pokey p;p.reset();p.write(15,0);p.write(8,base==114);p.write(9,0);p.tick(100);p.write(14,7);p.write(15,3);
  const unsigned first=base==28?24:83;
  p.tick(first-1);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf0);
  p.write(14,0);p.write(14,7);p.tick(5);p.write(9,0); // STIMER does not reset prescaler
  p.tick(base-6);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf0);
 }
 // Linked fast low timer wraps after 256 clocks, rather than reloading
 // AUDF every low underflow; high timer event follows terminal low by 3.
 Pokey p;p.reset();p.write(15,0);p.write(8,0x50);p.write(0,0x40);p.write(2,1);p.write(9,0);p.tick(4);p.write(14,3);
 p.tick(67);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf6);
 p.write(14,2);p.write(14,3);p.tick(255);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf6);
 p.tick(2);assert(p.read(14)==0xf6);p.tick(1);assert(p.read(14)==0xf4);
 // A complete high period is $0140+7 cycles.
 p.write(14,0);p.write(14,2);p.tick(0x140+6);assert(p.read(14)==0xf7);p.tick(1);assert(p.read(14)==0xf5);
 // Linked divided pair: low wraps at 256 divided pulses, high event
 // after the terminal low event and shared clocks never restart.
 Pokey q;q.reset();q.write(15,0);q.write(8,0x10);q.write(0,2);q.write(2,1);q.write(9,0);q.tick(20);q.write(14,3);q.write(15,3);
 q.tick(24+2*28);assert(q.read(14)==0xf6);q.write(14,2);q.write(14,3);
 q.tick(256*28-1);assert(q.read(14)==0xf7);q.tick(1);assert(q.read(14)==0xf6);q.tick(3);assert(q.read(14)==0xf4);
 // Disconnected cartridge POT inputs time out rather than read $FF forever.
 Pokey pot;pot.reset();assert(pot.read(0)==0xff&&pot.read(8)==0xff);
 pot.write(11,0x77);assert(pot.read(4)==0&&pot.read(8)==0xff);
 pot.tick(82);assert(pot.read(4)==0);pot.tick(1);assert(pot.read(4)==1);
 pot.tick(226*114);assert(pot.read(4)==227&&pot.read(8)==0xff);
 pot.tick(113);assert(pot.read(4)==227);pot.tick(1);
 for(unsigned i=0;i<8;++i)assert(pot.read(i)==228);
 assert(pot.read(8)==0);pot.tick(10000);assert(pot.read(4)==228);
 pot.write(15,7);pot.write(11,0);pot.tick(228);assert(pot.read(0)==228&&pot.read(8)==0xff);
 pot.tick(1);assert(pot.read(7)==229&&pot.read(8)==0);pot.write(11,0);assert(pot.read(3)==0&&pot.read(8)==0xff);
 pot.write(15,0);pot.tick(1000);assert(pot.read(0)==0);pot.write(15,3);pot.tick(83);assert(pot.read(0)==1);
 pot.reset();assert(pot.read(4)==0xff&&pot.read(8)==0xff);
 puts("PASS CP41/CP62: POTGO slow/fast scan completion and restart; delayed STIMER, /28 /114 phase, fast AUDF+8 IRQ and linked low-byte wrap/high-byte phase");
}
