// CP103: RIOT Port A pin sense vs Port B output-latch readback.
#include "core/Hardware.hpp"
#include <cstdio>
using namespace cipher7800;
int main(){
    unsigned total=0,pass=0;
    auto check=[&](bool ok){++total;pass+=ok;};
    for(unsigned bit=0;bit<8;++bit){
        const uint8_t m=uint8_t(1u<<bit);
        for(unsigned d=0;d<2;++d)for(unsigned l=0;l<2;++l)for(unsigned p=0;p<2;++p){
            Riot6532 r;r.reset();
            r.portAInputs=r.portBInputs=p?0xff:uint8_t(~m);
            r.write(0x280,l?m:0);r.write(0x281,d?m:0);
            r.write(0x282,l?m:0);r.write(0x283,d?m:0);
            // Independently derive expected pin and latch values from each condition.
            const bool a=p&&(!d||l),b=d?l:p;
            for(unsigned alias: {0u,8u,16u,24u}){
                check(bool(r.read(0x280+alias)&m)==a);
                check(bool(r.peek(0x280+alias)&m)==a);
                check(bool(r.read(0x282+alias)&m)==b);
                check(bool(r.peek(0x282+alias)&m)==b);
            }
        }
    }
    // Real host joystick changes while PA7 is actively programmed as output.
    Riot6532 r;r.reset();ConsoleInputs in{};
    r.write(0x280,0x80);r.write(0x281,0x80);r.write(0x286,0);
    in.pressed[3]=true;r.setInputs(in);
    check(!(r.read(0x280)&0x80));check(r.irqActive());
    check(bool(r.peek(0x285)&0x40));check(r.irqActive());
    check(bool(r.read(0x285)&0x40));check(!r.irqActive());
    r.write(0x287,0); // select rising edge
    r.write(0x280,0);r.write(0x280,0x80); // externally grounded: no pin transition
    check(!r.irqActive());check(!(r.read(0x280)&0x80));
    in.pressed[3]=false;r.setInputs(in);
    check(bool(r.read(0x280)&0x80));check(r.irqActive());
    r.read(0x285);r.write(0x286,0);r.write(0x280,0);
    check(r.irqActive());check(!(r.read(0x280)&0x80));
    r.read(0x285);in.pressed[3]=true;r.setInputs(in);
    check(!r.irqActive());r.write(0x281,0);check(!r.irqActive());
    check(!(r.peek(0x280)&0x80));
    std::printf("RIOT pin/latch and PA7 checks: %u/%u\n",pass,total);
    return pass==total?0:1;
}
