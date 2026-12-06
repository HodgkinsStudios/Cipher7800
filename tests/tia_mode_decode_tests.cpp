// CP82: TIA write address width and partial read bus driving in 2600 mode.
#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdio>
using namespace cipher7800;
int main(){
    std::array<uint8_t,4096> ram{}; Tia tia; Maria maria; Riot6532 riot;
    BiosStore bios; Cartridge cart; MemoryBus bus(ram,tia,maria,riot,bios,cart);
    auto reset=[&](){tia.reset();maria.reset();riot.reset();bus.reset(true);};
    auto read=[&](uint16_t a){bus.beginCpuInstruction();auto v=bus.cpuRead(a);bus.finishCpuInstruction();return v;};
    auto seed=[&](uint8_t v){bus.beginCpuInstruction();bus.cpuWrite(0x80,v);bus.finishCpuInstruction();};
    reset();bus.write(1,0x0d);assert(!bus.mariaEnabled()&&!bus.biosOverlay());
    tia.setTriggerPin(0,0x80);tia.setTriggerPin(1,0x80);
    bus.write(1,0x40);tia.setTriggerPin(0,0);tia.setTriggerPin(0,0x80);
    assert(tia.read(12)==0); // latch stays low after HMP1 writes
    for(auto a:{0x21,0x61,0x121,0x161,0x821,0x2021}){
        bus.write(uint16_t(a),0x80);assert(tia.registers[0x21]==0x80);
        assert(tia.registers[1]==0x40&&tia.read(12)==0);
    }
    for(auto a:{0x22,0x62,0x122,0x162,0x822,0x2022}){
        bus.write(uint16_t(a),0xa0);assert(tia.registers[0x22]==0xa0&&!tia.wsync);
    }
    bus.write(0x2b,0xff);for(unsigned i=0x20;i<=0x24;++i)assert(tia.registers[i]==0);
    for(unsigned a=0x2d;a<=0x3f;++a)bus.write(uint16_t(a),0xff);
    assert(tia.registers[1]==0x40&&!tia.wsync);
    bus.write(0x42,0x11);assert(tia.wsync);tia.wsync=false;
    // Collision registers drive D7/D6 (CXBLPF drives only D7). All other
    // bits are open bus, not the data last written to the same register.
    for(unsigned alias:{0u,0x10u,0x20u,0x30u,0x40u,0x100u,0x800u}){
        seed(0xfe);assert(read(uint16_t(alias+0))==0x3e);
        seed(0xfe);assert(read(uint16_t(alias+6))==0x7e);
        seed(0x7d);assert(read(uint16_t(alias+12))==0x7d);
        seed(0x7d);assert(read(uint16_t(alias+13))==0xfd);
        seed(0xbe);assert(read(uint16_t(alias+14))==0xbe);
    }
    bus.write(1,0);seed(0x12);assert(read(0x3c)==0x92);
    tia.inputPins[0]=0x80;seed(0x37);assert(read(0x38)==0x37); // no paddle attached
    tia.setPaddles(0,true,0,65535);tia.tickPaddles(114);seed(0x37);assert(read(0x38)==0xb7);
    seed(0x37);assert(read(0x39)==0x37);
    // The exact same $21/$22 addresses in native mode select MARIA palette
    // registers, not TIA motion. Native pin reads still use four bits.
    reset();bus.write(1,7);bus.write(0x21,0x44);bus.write(0x22,0x55);
    assert(maria.registers[1]==0x44&&maria.registers[2]==0x55);
    assert(!tia.registers[0x21]&&!tia.registers[0x22]&&!tia.wsync);
    puts("PASS CP82 TIA: 6-bit fallback writes, mirrored 4-bit reads, motion clear, WSYNC and VBLANK isolation, paddle and open-bus pins, native decode");
}
