// CP13 deterministic unofficial immediate instructions observed on NMOS 6502.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static Cipher7800CpuState run(std::vector<uint8_t> code,unsigned steps){
    std::vector<uint8_t> rom(32768,0xea);
    for(size_t i=0;i<code.size();++i)rom[i]=code[i];
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    auto* c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP13 deterministic NMOS"));
    for(unsigned j=0;j<steps;++j)assert(cipher7800_step_instruction(c)!=0);
    Cipher7800CpuState s{};s.struct_size=sizeof s;
    assert(cipher7800_cpu_state(c,&s));cipher7800_destroy(c);return s;
}
int main(){
    // ANC sets C from sign while preserving AND and N/Z.
    auto a=run({0xa9,0xf0,0x0b,0x80},2);
    assert(a.a==0x80 && (a.status&0x83)==0x81);
    a=run({0xa9,0xf0,0x2b,0x0f},2);
    assert(a.a==0 && (a.status&0x83)==0x02);
    // ALR performs AND, then LSR; carry gets pre-shift low bit.
    a=run({0xa9,0x0f,0x4b,0x07},2);
    assert(a.a==0x03 && (a.status&0x83)==0x01);
    // AXS/SBX computes X=(A&X)-immediate, leaves A alone.
    a=run({0xa9,0x0f,0xaa,0xcb,0x02},3);
    assert(a.a==0x0f&&a.x==0x0d&&(a.status&1u));
    a=run({0xa9,0x0f,0xaa,0xcb,0x10},3);
    assert(a.x==0xff && (a.status&1u)==0 && (a.status&0x80u));
    puts("PASS CP13 stable NMOS immediate ANC ALR AXS flags and registers");
}
