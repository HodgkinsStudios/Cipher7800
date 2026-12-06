#include "core/Hardware.hpp"
#include "core/Emulator.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
    Tia tia;tia.reset();
    tia.setPaddles(0,true,0,21845);tia.setPaddles(1,true,43690,65535);
    tia.write(1,0x80);tia.tickPaddles(100000);
    for(unsigned i=0;i<4;++i)assert(!tia.read(8+i));
    tia.write(1,0);unsigned elapsed=0;
    for(unsigned i=0;i<4;++i){
        const unsigned deadline=Tia::paddleClocks(tia.paddlePosition[i]);
        tia.tickPaddles(deadline-elapsed-1);assert(!tia.read(8+i));
        tia.tickPaddles(1);assert(tia.read(8+i)==0x80);elapsed=deadline;
    }
    tia.write(1,0x80);tia.write(1,0);tia.tickPaddles(57);assert(!tia.read(8));
    tia.setPaddles(0,true,65535,21845);tia.tickPaddles(12939);assert(tia.read(8)==0x80);
    tia.write(1,0x80);tia.tickPaddles(100000);tia.write(1,0);assert(!tia.read(8));
    tia.setPaddles(0,false,0,0);assert(!tia.read(8));
    // Exercise the actual emulator bus and CPU time, not just the isolated TIA.
    Emulator em;std::string err;
    std::vector<uint8_t> rom(32768,0xea);
    // NOP then JMP back; all clocks are accounted for in instruction and frame stepping.
    rom[0]=0xea;rom[1]=0x4c;rom[2]=0;rom[3]=0x80;rom[32764]=0;rom[32765]=0x80;
    assert(em.loadRomMemory(rom.data(),rom.size(),"paddle-fixture",err));
    em.setPaddles(0,true,0,65535,true,false);em.setPaddles(1,true,10000,20000,false,true);
    assert(em.bus().read(0x280)==0x7b);assert(em.bus().read(0x0c)==0x80&&em.bus().read(0x0d)==0x80);
    ConsoleInputs input{};input.pressed.fill(true);em.setInputs(input);assert(em.bus().read(0x280)==0x7b);
    em.bus().write(0x281,0x80);em.bus().write(0x280,0x80);
    assert(!(em.bus().read(0x280)&0x80)); // held paddle switch grounds PA7
    em.setPaddles(0,true,0,65535,false,false);
    assert(em.bus().read(0x280)&0x80); // releasing switch exposes high output latch
    em.setPaddles(0,true,0,65535,true,false);assert(!(em.bus().read(0x280)&0x80));
    em.bus().write(0x281,0);
    em.bus().write(1,0x80);em.bus().write(1,0);
    unsigned clocks=0;while(clocks<114)clocks+=em.stepInstruction();assert(em.bus().read(8)==0x80);assert(em.bus().read(9)==0);
    // WSYNC stalls the CPU, but the charge circuit still advances.
    em.bus().write(0x24,0);em.stepFrame();assert(em.bus().read(9)==0x80);
    em.bus().write(0x101,0x80);assert(em.bus().read(0x108)==0);
    em.reset();assert(em.paddlesConnected(0)&&em.paddlesConnected(1));assert(em.bus().read(0x280)==0xff);
    em.setLightGun(0,true,-1,-1,false);assert(!em.paddlesConnected(0)&&em.lightGunConnected(0));
    em.setPaddles(0,true,0,0,false,false);assert(!em.lightGunConnected(0)&&em.paddlesConnected(0));
    em.setPaddles(0,false,0,0,false,false);assert(!em.paddlesConnected(0));
    input={};input.pressed[4]=true;em.setInputs(input);em.bus().write(0x283,0x04);assert(em.bus().read(8)==0x80);
    puts("PASS CP80: four paddle thresholds, charge/discharge, position change, SWCHA DDR, CPU/WSYNC clocks, controller exclusivity and reset");
}
