#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using cipher7800::Pokey;
static std::vector<unsigned> events(Pokey& p,unsigned n,uint8_t irq){
 std::vector<unsigned> v; p.write(14,irq);
 for(unsigned t=1;t<=n;++t){p.tick(1);if(!(p.read(14)&irq)){v.push_back(t);p.write(14,0);p.write(14,irq);}}
 return v;
}
static void setup(Pokey& p,uint8_t sk,uint8_t ctl,uint8_t a,uint8_t b){p.reset();p.write(8,ctl);p.write(0,a);p.write(2,b);p.write(15,sk);p.write(9,0);}
int main(){
 Pokey p;
 setup(p,3,0x40,0,255);assert((events(p,26,1)==std::vector<unsigned>{8,12,16,20,24}));
 setup(p,11,0x40,0,255);assert((events(p,26,1)==std::vector<unsigned>{8,14,20,26}));
 setup(p,0x8b,0x40,0,255);assert((events(p,26,1)==std::vector<unsigned>{8,12,16,20,24}));
 // Timer 2 resets timer 1 even on a mark; a faster timer 2 suppresses timer 1.
 for(unsigned sk:{11u,0x8bu}){setup(p,sk,0,2,0);assert(events(p,500,1).empty());}
 // Shared divided clock phase is not restarted by resync.
 for(unsigned slow:{0u,1u}){setup(p,11,slow,0,255);unsigned f=slow?83:24,d=slow?114:28;assert((events(p,f+3*d,1)==std::vector<unsigned>{f,f+d,f+2*d,f+3*d}));}
 // Force break selects the timer 2 tone, not a constant-low physical pin.
 setup(p,0x8b,0,255,0);p.tick(23);bool pin=p.serialOutputPin();assert(!p.serialDataBit());p.tick(1);assert(p.serialOutputPin()!=pin);p.tick(28);assert(p.serialOutputPin()==pin);
 // Linked fast pair: terminal high event resync extends the period by two clocks.
 setup(p,0x8b,0x50,0,0);assert((events(p,30,2)==std::vector<unsigned>{11,20,29}));
 // Back-to-back resyncs are distinct: timer 1 at T+23, timer 2 at T+24.
 setup(p,11,0x40,15,0);assert((events(p,45,1)==std::vector<unsigned>{23,45}));
 // Disabling two-tone before the scheduled reload cancels the pending resync.
 setup(p,11,0x40,0,255);p.tick(8);p.write(15,3);assert((events(p,8,1)==std::vector<unsigned>{4,8}));
 // Simultaneous qualifying events toggle the pin once, not twice.
 setup(p,11,0,0,0);p.tick(23);pin=p.serialOutputPin();p.tick(1);assert(pin!=p.serialOutputPin());p.write(15,3);p.write(15,11);assert(!p.serialOutputPin());
 puts("PASS POKEY two-tone: mark/space, delayed fast reload, shared clocks, linked pair, force-break pin, disable and simultaneous events");
}
