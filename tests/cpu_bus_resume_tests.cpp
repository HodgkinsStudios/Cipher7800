// Direct transcript verification: a suspended JSR must not repeat stack writes
// or operand reads. No ROM or BIOS dependencies.
#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
using namespace cipher7800;
int main(){
 std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge cart;
 MemoryBus bus(ram,tia,maria,riot,bios,cart);Cpu6502C cpu;
 cpu.reset(0x1800);bus.write(0x1800,0x20);bus.write(0x1801,0x34);bus.write(0x1802,0x12);
 unsigned slots=5,total=0;
 bus.setCpuClock([&](unsigned n){unsigned used=std::min(n,slots);slots-=used;total+=used;return used;});
 const auto initial=cpu;
 try{cpu.step(bus);assert(false);}catch(const MemoryBus::WindowEnd&){cpu=initial;}
 assert(total==5);assert(bus.read(0x1fd)==0x18);assert(bus.read(0x1fc)==0x02);
 // An external agent changes earlier operand and stack data. Replay must
 // use captured low operand and leave both already-committed writes alone.
 bus.write(0x1801,0x99);bus.write(0x1fd,0x77);bus.write(0x1fc,0x66);bus.write(0x1802,0x56);
 slots=1;assert(cpu.step(bus)==6);assert(total==6);assert(cpu.pc==0x5634);assert(cpu.sp==0xfb);
 assert(bus.read(0x1fd)==0x77);assert(bus.read(0x1fc)==0x66);
 // Fractional slow access: first RIOT read uses one clock, second two.
 cpu.reset(0x1800);bus.reset();bus.write(0x1800,0xad);bus.write(0x1801,0x84);bus.write(0x1802,2);
 bus.write(0x1803,0xad);bus.write(0x1804,0x84);bus.write(0x1805,2);
 slots=4;total=0;assert(cpu.step(bus)==4);assert(total==4);
 const auto second=cpu;slots=4;
 try{cpu.step(bus);assert(false);}catch(const MemoryBus::WindowEnd&){cpu=second;}
 assert(total==8);slots=1;assert(cpu.step(bus)==5);assert(total==9);
 // A native input read drives D7, not the write-side TIA storage.
 bus.reset();bus.setCpuClock({});tia.inputPins[4]=0x80;
 bus.write(0x1c,0x55);bus.write(0x1800,0x3a);
 bus.beginCpuInstruction();assert(bus.cpuRead(0x1800)==0x3a);bus.finishCpuInstruction();
 bus.beginCpuInstruction();assert(bus.cpuRead(0x1c)==0xba);bus.finishCpuInstruction();
 // A DMA RAM read drives the bus before the next CPU read.
 assert(bus.dmaRead(0x1800)==0x3a);
 bus.beginCpuInstruction();assert(bus.cpuRead(0x28)==0xba);bus.finishCpuInstruction();
 puts("PASS CP36: replay preserves captured reads, never repeats writes, and carries partial slow access clocks");
}
