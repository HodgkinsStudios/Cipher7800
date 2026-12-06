// CP34: cartridge POKEY init phase and readable timer IRQ status.
#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
int main(){
    Pokey p;p.reset();p.write(8,0x80);p.tick(87);p.write(15,0);p.tick(17);
    assert(p.read(10)==0xff);p.tick(100);assert(p.read(10)==0xff);
    p.write(15,3);p.tick(4);assert(p.read(10)==0x1f);
    // Published 9-bit RANDOM observations at scanline-spaced intervals.
    p.tick(378);for(unsigned v:{0x00,0xdf,0xee,0x16,0xb9}){
        assert(p.read(10)==v);p.tick(114);
    }
    const auto initial=p.read(10);p.tick(511);assert(p.read(10)==initial);
    // Hold divided clocks in SKCTL init while STIMER reloads. The reset
    // strobe itself cannot assert a timer IRQ; the first /28 pulse after
    // init release is measured at clock 24 (Altirra HW Reference §5.2).
    p.reset();p.write(15,0);p.write(14,7);p.write(9,0);p.tick(100);
    assert(p.read(14)==0xf7);p.write(15,3);p.tick(23);assert(p.read(14)==0xf7);
    p.tick(1);assert(p.read(14)==0xf0);p.write(14,5);assert(p.read(14)==0xf2);
    p.write(14,0);assert(p.read(14)==0xf7);p.tick(500);assert(p.read(14)==0xf7);
    p.write(14,7);assert(p.read(14)==0xf7);p.tick(28);assert(p.read(14)==0xf0);
    p.reset();p.write(15,0);p.write(8,0x40);p.write(14,7);p.write(9,0);p.tick(4);
    assert(p.read(14)==0xf7);p.tick(3);assert(p.read(14)==0xf7);
    p.tick(1);assert(p.read(14)==0xf6); // direct clock is active during init
    p.write(15,3);p.tick(23);assert(p.read(14)==0xf6);
    p.tick(1);assert(p.read(14)==0xf0);
    std::puts("PASS CP34 POKEY SKCTL initialization, measured 9-bit RANDOM, divided-clock gating and timer IRQST");
}
