// CP08: 6532 PA7 edge sense/IRQ, timer read aliases and CPU IRQ vector.
// All test ROM content here is original synthetic machine code.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static Cipher7800Core* makeCore(bool pa7Handler){
    std::vector<uint8_t> rom(0x8000,0xea);
    rom[0]=0x58; // CLI
    rom[1]=0x4c;rom[2]=1;rom[3]=0x80; // JMP $8001
    rom[0x100]=0xe6;rom[0x101]=0x40; // INC $40 (IRQ entry marker)
    rom[0x102]=0xad;rom[0x103]=pa7Handler?0x85:0x84;rom[0x104]=0x02;
    rom[0x105]=0x40; // RTI
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;rom[0x7ffe]=0;rom[0x7fff]=0x81;
    auto* c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"RIOT IRQ synthetic"));
    return c;
}
static Cipher7800CpuState cpu(Cipher7800Core*c){Cipher7800CpuState s{};s.struct_size=sizeof(s);assert(cipher7800_cpu_state(c,&s));return s;}
int main(){
    {
        auto* c=makeCore(false);
        // Edge is latched while disabled, then enabled through address decode.
        cipher7800_set_inputs(c,1u<<3); // P1 right lowers PA7
        assert((cipher7800_debug_read(c,0x285)&0x40)!=0);
        assert((cipher7800_debug_read(c,0x285)&0x40)==0); // flags read acknowledges edge
        cipher7800_debug_write(c,0x287,0xa5); // positive, IRQ on; data ignored
        cipher7800_set_inputs(c,0); // high-going edge
        assert((cipher7800_debug_read(c,0x285)&0x40)!=0);
        cipher7800_debug_write(c,0x286,0); // negative, IRQ on
        cipher7800_set_inputs(c,1u<<3);
        assert((cipher7800_debug_read(c,0x285)&0x40)!=0);
        // IO DDRA drives the effective pin level, triggering PA7 as an output.
        cipher7800_set_inputs(c,0);cipher7800_debug_read(c,0x285);
        cipher7800_debug_write(c,0x280,0x7f); // PA7 output latch low but DDR still inputs
        assert((cipher7800_debug_read(c,0x285)&0x40)==0);
        cipher7800_debug_write(c,0x281,0x80);
        assert((cipher7800_debug_read(c,0x285)&0x40)!=0);
        // Timer read aliases at A3=1 (0x28C) must read INTIM as well and
        // select IRQ enable; old code returned an unrelated register.
        cipher7800_debug_write(c,0x294,1);
        assert(cipher7800_step_instruction(c)==2); // CLI
        assert(cipher7800_step_instruction(c)==3); // JMP (timer underflows)
        assert((cipher7800_debug_read(c,0x285)&0x80)!=0);
        assert(cipher7800_debug_read(c,0x28c)==0xfc);
        assert((cipher7800_debug_read(c,0x285)&0x80)==0);
        cipher7800_destroy(c);
    }
    {
        auto* c=makeCore(false);
        cipher7800_debug_write(c,0x29c,3); // timer IRQ enabled, /1
        assert(cipher7800_step_instruction(c)==2); // CLI
        assert(cipher7800_step_instruction(c)==3); // JMP: timer has just expired
        assert(cipher7800_step_instruction(c)==7); // IRQ entry at $8100
        assert(cpu(c).pc==0x8100);
        assert(cipher7800_step_instruction(c)==5); // INC $40
        assert(cipher7800_debug_read(c,0x40)==1);
        assert(cipher7800_step_instruction(c)>=4); // LDA $0284 clears IRQ
        assert((cipher7800_debug_read(c,0x285)&0x80)==0);
        assert(cipher7800_step_instruction(c)==6); // RTI
        assert(cpu(c).pc==0x8001);
        cipher7800_destroy(c);
    }
    {
        auto* c=makeCore(true);
        cipher7800_debug_write(c,0x286,0); // negative edge, IRQ enabled
        cipher7800_set_inputs(c,1u<<3);
        assert(cipher7800_step_instruction(c)==2); // CLI
        // NMOS IRQ polling samples the prior I state: one instruction
        // following CLI executes before a pending IRQ is accepted.
        assert(cipher7800_step_instruction(c)==3); // JMP after CLI
        assert(cipher7800_step_instruction(c)==7); // deferred IRQ entry
        assert(cpu(c).pc==0x8100);
        assert(cipher7800_step_instruction(c)==5);
        assert(cipher7800_debug_read(c,0x40)==1);
        assert(cipher7800_step_instruction(c)>=4); // LDA $0285 clears PA7 flag
        assert((cipher7800_debug_read(c,0x285)&0x40)==0);
        assert(cipher7800_step_instruction(c)==6); // RTI
        assert(cpu(c).pc==0x8001);
        cipher7800_destroy(c);
    }
    puts("PASS CP08 RIOT PA7 rising/falling/output edge, timer aliases, timer+edge CPU IRQ vectors");
}
