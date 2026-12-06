// CP40: Compare every implemented opcode under unrestricted and one-clock
// bus windows. This is scheduler-equivalence coverage, not an independent
// CPU opcode semantics oracle. It checks all bus-visible fixture state.
#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
struct Fixture {
 std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge cart;
 MemoryBus bus{ram,tia,maria,riot,bios,cart};Cpu6502C cpu;
 unsigned elapsed=0,attempts=0,ticks=0;
 Fixture(unsigned op,unsigned variant){
  tia.reset();maria.reset();riot.reset();
  std::vector<uint8_t> bytes(32768,0xea);bytes[32762]=0x55;bytes[32763]=0x88;bytes[32766]=0x66;bytes[32767]=0x99;
  std::string e;assert(cart.loadMemory(bytes.data(),bytes.size(),"bus fixture",e));
  for(unsigned i=0;i<ram.size();++i)ram[i]=uint8_t(i*13u+variant*71u);
  const uint16_t pc=variant&1?0x18fdu:0x1800u;
  cpu.reset(pc);cpu.a=uint8_t(0x59u+variant*17u);cpu.x=variant&2?0x81u:1u;cpu.y=variant&2?0x97u:2u;
  cpu.status=uint8_t(0x20u|(variant&1?0xcbu:0u)|(variant&4?4u:0u));cpu.sp=0xfbu;
  // Absolute/indirect indexed accesses exercise normal, page-crossed and
  // slow I/O addresses. Zero-page pointers remain in ordinary RAM.
  const uint8_t lo=variant&2?0xfeu:0x80u, hi=variant&4?2u:0x18u;
  bus.write(pc,uint8_t(op));bus.write(pc+1,lo);bus.write(pc+2,hi);
  bus.write(lo,lo);bus.write(uint8_t(lo+1),hi);
  riot.write(0x295,19); // timer /8 with IRQ enabled
 }
 void run(bool split){
  while(true){
   const auto snapshot=cpu;unsigned left=split?1:100;++attempts;
   bus.setCpuClock([&](unsigned n){unsigned used=std::min(n,left);left-=used;elapsed+=used;riot.tick(used);return used;});
   try{ticks=cpu.step(bus);break;}catch(const MemoryBus::WindowEnd&){cpu=snapshot;assert(split&&attempts<=20);}
  }
  bus.setCpuClock({});
 }
};
int main(){
 unsigned decoded=0,unhandled=0,cases=0;
 for(unsigned op=0;op<256;++op)for(unsigned v=0;v<8;++v){
  Fixture a(op,v),b(op,v);a.run(false);b.run(true);
  const auto& x=a.cpu;const auto& y=b.cpu;
  if(a.ticks!=b.ticks||a.elapsed!=b.elapsed||(!x.halted&&a.elapsed!=a.ticks)){
   std::fprintf(stderr,"opcode %02x case %u: returned %u/%u clocks, actual %u/%u\n",op,v,a.ticks,b.ticks,a.elapsed,b.elapsed);return 1;
  }
  assert(x.pc==y.pc&&x.a==y.a&&x.x==y.x&&x.y==y.y&&x.sp==y.sp&&x.status==y.status&&x.cycles==y.cycles&&x.halted==y.halted&&x.illegalOpcode==y.illegalOpcode&&x.irqDefer==y.irqDefer&&x.irqSampled==y.irqSampled&&x.irqSampledSources==y.irqSampledSources&&x.irqPollValid==y.irqPollValid);
  assert(a.ram==b.ram&&a.tia.registers==b.tia.registers&&a.maria.registers==b.maria.registers&&a.riot.ram==b.riot.ram&&a.riot.registers==b.riot.registers);
  assert(a.riot.timerValue==b.riot.timerValue&&a.riot.timerTicks==b.riot.timerTicks&&a.riot.timerAccumulator==b.riot.timerAccumulator&&a.riot.irqActive()==b.riot.irqActive());
  if(v==0){if(x.halted)++unhandled;else ++decoded;}++cases;
 }
 assert(decoded==242&&unhandled==14);
 std::printf("PASS CP40: %u fragmented/unfragmented opcode cases; %u decoded and %u unhandled; matching elapsed bus clocks and hardware state\n",cases,decoded,unhandled);
}
