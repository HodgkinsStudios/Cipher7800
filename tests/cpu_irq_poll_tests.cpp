#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdio>
using namespace cipher7800;
struct Rig {
 std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge cart;MemoryBus bus{ram,tia,maria,riot,bios,cart};Cpu6502C cpu;
 unsigned cycles=0,edge=0;
 Rig(uint16_t pc,unsigned when):edge(when){cpu.reset(pc);cpu.status=0x20;riot.reset();riot.timerIrqEnabled=true;bus.setCpuClock([&](unsigned n){cycles+=n;if(cycles>=edge)riot.timerUnderflow=true;return n;});}
 void put(uint16_t a,uint8_t v){bus.write(a,v);}
};
int main(){
 // IRQ asserted on cycle 1 of SEI is accepted despite I becoming set.
 {Rig r(0x1800,1);r.put(0x1800,0x78);assert(r.cpu.step(r.bus)==2);assert(r.cpu.status&4);assert(r.cpu.irqRequested());assert(r.cpu.step(r.bus)==7);}
 // IRQ on the last cycle of NOP is too late for that instruction's poll.
 {Rig r(0x1800,2);r.put(0x1800,0xea);r.put(0x1801,0xea);assert(r.cpu.step(r.bus)==2);assert(!r.cpu.irqRequested());assert(r.cpu.step(r.bus)==2);assert(r.cpu.irqRequested());assert(r.cpu.step(r.bus)==7);}
 // Taken same-page branch polls before operand fetch, not dummy fetch.
 {Rig r(0x1800,2);r.put(0x1800,0xd0);r.put(0x1801,0);assert(r.cpu.step(r.bus)==3);assert(!r.cpu.irqRequested());}
 // Page-crossing taken branch has a later poll before the fourth cycle.
 {Rig r(0x18fd,3);r.put(0x18fd,0xd0);r.put(0x18fe,1);assert(r.cpu.step(r.bus)==4);assert(r.cpu.irqRequested());}
 // A sampled level remains recognized even after the device drops IRQ.
 {Rig r(0x1800,1);r.put(0x1800,0xea);assert(r.cpu.step(r.bus)==2);r.riot.timerUnderflow=false;r.edge=999;assert(r.cpu.irqRequested());assert(r.cpu.step(r.bus)==7);}
 puts("PASS CP45: NMOS IRQ polling, SEI, late IRQ, same-page/cross-page branch and latched IRQ");
}
