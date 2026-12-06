#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <cstdint>
int main(){
    std::vector<uint8_t> rom(32768,0xea);
    rom[0]=0x58; // CLI
    rom[1]=0xe6;rom[2]=0x40; // INC $40 - must run before IRQ
    rom[3]=0x4c;rom[4]=3;rom[5]=0x80;
    rom[0x100]=0x40; // IRQ handler RTI
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;rom[0x7ffe]=0;rom[0x7fff]=0x81;
    auto* c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP13 IRQ pipeline"));
    cipher7800_debug_write(c,0x286,0); // Falling PA7, interrupt enabled
    cipher7800_set_inputs(c,1u<<3); // Assert PA7 IRQ while CPU I flag still set
    assert(cipher7800_step_instruction(c)==2); // CLI
    assert(cipher7800_step_instruction(c)==5); // INC $40 (latency)
    assert(cipher7800_debug_read(c,0x40)==1);
    assert(cipher7800_step_instruction(c)==7); // IRQ vector now accepted
    Cipher7800CpuState s{};s.struct_size=sizeof s;
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x8100);
    // A still-asserted IRQ is recognized immediately after RTI restores I.
    assert(cipher7800_step_instruction(c)==6);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x8003);
    assert(cipher7800_step_instruction(c)==7);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x8100);
    cipher7800_destroy(c);
    puts("PASS CP13 NMOS CLI IRQ polling delay executes intervening instruction; RTI has no delay");
}
