// CP11 stable NMOS 6502 unofficial opcodes and RMW side effects.
// No original game ROM data in this suite.
#include "cipher7800/core_api.h"
#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
struct Result{Cipher7800CpuState cpu{};uint8_t memory=0;unsigned clocks=0;};
Result check(uint8_t opcode,uint8_t mem,uint8_t acc,uint8_t x,uint8_t carry){
    std::vector<uint8_t> rom(0x8000,0xea);
    unsigned i=0;
    rom[i++]=0xa9;rom[i++]=acc; // LDA #$xx
    rom[i++]=0xa2;rom[i++]=x;   // LDX #$xx
    rom[i++]=carry?0x38:0x18; // SEC or CLC
    rom[i++]=opcode;rom[i++]=0x40; // opcode $0040
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"nmos-opcodes"));
    cipher7800_debug_write(c,0x40,mem);
    for(int n=0;n<3;++n)assert(cipher7800_step_instruction(c)>0);
    Result r;r.clocks=cipher7800_step_instruction(c);
    r.cpu.struct_size=sizeof r.cpu;assert(cipher7800_cpu_state(c,&r.cpu));
    r.memory=cipher7800_debug_read(c,0x40);
    cipher7800_destroy(c);return r;
}
// NMOS store-high model: normal indexed writes and address corruption on
// page carry. Check exact write destination, SP, flags, and bus clock count.
static void masked_store(uint8_t opcode,bool cross){
    using namespace cipher7800;
    std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge cart;
    MemoryBus bus{ram,tia,maria,riot,bios,cart};Cpu6502C cpu;
    tia.reset();maria.reset();riot.reset();
    std::vector<uint8_t> rom(32768,0xea);rom[0]=opcode;
    const uint8_t lo=cross?0xff:0xfe;
    rom[1]=opcode==0x93?0x40:lo;rom[2]=0x19;
    std::string e;assert(cart.loadMemory(rom.data(),rom.size(),"masked store fixture",e));
    bus.write(0x40,lo);bus.write(0x41,0x19);
    bus.write(0x1800,0x77);bus.write(0x19ff,0x77);bus.write(0x1a00,0x77);
    cpu.reset(0x8000);cpu.a=0x3c;cpu.x=opcode==0x9c?1:0x18;cpu.y=opcode==0x9c?0x18:1;
    cpu.status=0x65;cpu.sp=0xfd;
    unsigned elapsed=0;bus.setCpuClock([&](unsigned n){elapsed+=n;return n;});
    assert(cpu.step(bus)==(opcode==0x93?6u:5u));bus.setCpuClock({});
    assert(elapsed==(opcode==0x93?6u:5u));
    assert(bus.read(cross?0x1800:0x19ff)==0x18);
    assert(bus.read(cross?0x19ff:0x1800)==0x77&&bus.read(0x1a00)==0x77);
    assert(cpu.sp==(opcode==0x9b?0x18:0xfd)&&cpu.status==0x65&&!cpu.halted);
}
int main(){
    for(uint8_t op:{0x93,0x9f,0x9e,0x9c,0x9b}){masked_store(op,false);masked_store(op,true);}
    assert(cipher7800_official_opcode_count()==151);
    auto lax=check(0xa7,0x82,0,0,0);
    assert(lax.clocks==3 && lax.cpu.a==0x82 && lax.cpu.x==0x82 && (lax.cpu.status&0x80));
    auto sax=check(0x87,0xff,0xf3,0x5a,0);
    assert(sax.clocks==3 && sax.memory==0x52);
    auto slo=check(0x07,0x81,0x10,0,0);
    assert(slo.clocks==5 && slo.memory==0x02 && slo.cpu.a==0x12 && (slo.cpu.status&1));
    auto rla=check(0x27,0x81,0xff,0,1);
    assert(rla.clocks==5 && rla.memory==0x03 && rla.cpu.a==3 && (rla.cpu.status&1));
    auto sre=check(0x47,0x03,0x0f,0,0);
    assert(sre.clocks==5 && sre.memory==1 && sre.cpu.a==0x0e && (sre.cpu.status&1));
    auto rra=check(0x67,0x03,1,0,0);
    assert(rra.clocks==5 && rra.memory==1 && rra.cpu.a==3 && !(rra.cpu.status&1));
    auto dcp=check(0xc7,0x11,0x10,0,0);
    assert(dcp.clocks==5 && dcp.memory==0x10 && (dcp.cpu.status&3)==3);
    auto isc=check(0xe7,0x10,0x20,0,1);
    assert(isc.clocks==5 && isc.memory==0x11 && isc.cpu.a==0x0f);
    auto nop=check(0x04,0x55,0x45,0,1);
    assert(nop.clocks==3 && nop.memory==0x55 && nop.cpu.a==0x45);
    auto unknown=check(0x8b,0x00,0x45,0,1);
    assert(unknown.clocks==0 && unknown.cpu.halted && unknown.cpu.illegal_opcode==0x8b);
    std::puts("PASS CP11 NMOS LAX SAX SLO RLA SRE RRA DCP ISC, NOP read, unstable halt, 151 official count");
}
