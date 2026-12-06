// CP77: IRQ is a wired signal independent of POKEY audio registers and
// whether software currently has that device's I/O window selected.
#include "core/Emulator.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace cipher7800;
static std::vector<uint8_t> fixture(unsigned version,unsigned audio,unsigned irq,const std::vector<unsigned>& bases,unsigned legacy=0){
 std::vector<uint8_t> v(128+16384,0xea);std::fill_n(v.begin(),128,0);v[0]=version;std::memcpy(v.data()+1,"ATARI7800",9);v[51]=0x40;v[53]=legacy>>8;v[54]=legacy;v[55]=v[56]=1;v[67]=audio;v[69]=irq;
 auto p=v.begin()+128;std::vector<uint8_t> code{0x78};
 auto write=[&](unsigned addr,unsigned value){code.insert(code.end(),{0xa9,uint8_t(value),0x8d,uint8_t(addr),uint8_t(addr>>8)});};
 for(auto b:bases){write(b+15,3);write(b+8,0x40);write(b,127);write(b+14,1);write(b+9,0);}
 code.push_back(0x58);const unsigned loop=0xc000+code.size();code.insert(code.end(),{0x85,0x24,0x4c,uint8_t(loop),uint8_t(loop>>8)});std::copy(code.begin(),code.end(),p);
 code={0xee,0,0x18};for(auto b:bases)write(b+14,0);code.push_back(0x40);std::copy(code.begin(),code.end(),p+0x100);
 p[0x3ffa]=p[0x3ffe]=0;p[0x3ffb]=p[0x3fff]=0xc1;p[0x3ffc]=0;p[0x3ffd]=0xc0;
 p[0x3008]=0x4c;p[0x3009]=0;p[0x300a]=0xc0;return v;
}
int main(){
 Pokey pk;pk.reset();pk.write(8,0x40);pk.write(0,2);pk.write(14,1);pk.write(9,0);pk.tick(9);assert(!pk.irqActive());pk.tick(1);assert(pk.irqActive()&&!(pk.read(14)&1));assert(pk.irqActive());pk.write(14,0);assert(!pk.irqActive()&&pk.read(14)==0xf7);pk.tick(1000);assert(!pk.irqActive());
 struct Variant{unsigned audio,base,flag;};
 unsigned cases=0;std::string err;
 for(const auto variant:{Variant{1,0x440,2},Variant{2,0x450,1},Variant{4,0x800,1},Variant{5,0x4000,1}})
 for(unsigned irq=0;irq<4;++irq)for(bool biosMode:{false,true}){
  Emulator e;auto rom=fixture(4,variant.audio,irq,{variant.base});assert(e.loadRomMemory(rom.data(),rom.size(),"IRQ fixture",err)&&e.running());
  if(biosMode){std::vector<uint8_t> bios(4096,0xea);const uint8_t boot[]={0xa9,2,0x85,1,0xa9,7,0x85,1};std::copy(std::begin(boot),std::end(boot),bios.begin());bios[0xffc]=0;bios[0xffd]=0xf0;assert(e.loadBiosMemory(bios.data(),bios.size(),err));assert(e.bus().irqSources()==0);}
  e.stepFrame();assert(e.nativeEntryFrame()&&!e.cpu().halted);const bool wired=bool(irq&variant.flag);
  assert(e.bus().read(0x1800)==unsigned(wired));assert(e.frameTiming().riotIrqEntries==0&&e.frameTiming().ymIrqEntries==0);
  assert(e.frameTiming().pokey1IrqEntries==unsigned(wired&&variant.flag==1));assert(e.frameTiming().pokey2IrqEntries==unsigned(wired&&variant.flag==2));
  assert(!e.bus().irqActive()); // handler clears IRQEN; unwired pin never reaches SALLY
  assert(bool(e.bus().read(variant.base+14)&1)==wired);
  ++cases;
 }
 // Dual chip fixtures: exercise each independently and both simultaneously.
 for(unsigned irq=0;irq<4;++irq)for(unsigned base:{0x440u,0x450u}){
  Emulator e;auto rom=fixture(4,3,irq,{base});assert(e.loadRomMemory(rom.data(),rom.size(),"dual",err));e.stepFrame();const unsigned bit=base==0x440?2:1;assert(e.bus().read(0x1800)==bool(irq&bit));assert(!e.bus().irqActive());++cases;
 }
 // A v3 POKEY can maintain status flags, but must not assert a CPU IRQ
 // solely because unused v4 bytes contain data.
 {Emulator e;auto rom=fixture(3,0,3,{0x450},0x0040);assert(e.loadRomMemory(rom.data(),rom.size(),"legacy IRQ",err));e.stepFrame();assert(e.bus().read(0x1800)==0&&!(e.bus().read(0x45e)&1)&&!e.bus().irqActive());++cases;}
 // Wired-OR source mask retains all sources independently; clearing one
 // does not clear another. No IRQ routing from unattached expansion flags.
 {Emulator e;auto rom=fixture(4,11,7,{});assert(e.loadRomMemory(rom.data(),rom.size(),"all audio",err));auto& b=e.bus();for(unsigned base:{0x440u,0x450u}){b.write(base+8,0x40);b.write(base,0);b.write(base+14,1);b.write(base+9,0);}e.stepInstruction();e.stepInstruction();e.stepInstruction();e.stepInstruction();e.stepInstruction();
  assert((b.irqSources()&6)==6);b.write(0x45e,0);assert((b.irqSources()&6)==4);auto& ym=b.ym2151();auto reg=[&](unsigned r,unsigned v){ym.write(0,r);ym.write(1,v);};reg(0x10,255);reg(0x11,3);reg(0x14,5);ym.tick(64);assert(b.irqSources()==12);b.write(0x44e,0);assert(b.irqSources()==8);reg(0x14,0x10);assert(b.irqSources()==0);}
 // An IRQ at the penultimate cycle remains pending with its source even
 // after the chip is acknowledged, including suspension at the last cycle.
 {std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge c;auto v=fixture(4,2,1,{});assert(c.loadMemory(v.data(),v.size(),"poll",err));c.resetMapping();MemoryBus b(ram,tia,maria,riot,bios,c);Cpu6502C cpu;cpu.reset(0x1800);cpu.status=0x20;b.write(0x1800,0xea);b.write(0x45e,1);b.write(0x458,0x40);b.write(0x450,0);b.write(0x459,0);c.pokey().tick(7);
  const auto snapshot=cpu;unsigned slots=1;b.setCpuClock([&](unsigned n){const unsigned used=std::min(n,slots);slots-=used;c.pokey().tick(used);return used;});bool suspended=false;try{cpu.step(b);}catch(const MemoryBus::WindowEnd&){cpu=snapshot;suspended=true;}assert(suspended&&b.irqSources()==MemoryBus::IrqPokey1);b.write(0x45e,0);assert(!b.irqActive());slots=20;assert(cpu.step(b)==2&&cpu.irqRequested()&&cpu.irqSampledSources==MemoryBus::IrqPokey1);assert(cpu.step(b)==7&&cpu.pc==0xc100&&cpu.irqSampledSources==0);}
 printf("PASS CP77 POKEY IRQ: %u CPU fixtures, declared wiring, single/dual chip status, wired-OR YM+POKEY, acknowledge, native gating, replay-safe sampled source\n",cases);
}
