// CP18: NMOS 6502 stack/subroutine bus phase and discarded I/O reads.
// All machine code and memory are synthetic; no game ROM data.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static Cipher7800Core* make(const std::vector<uint8_t>& program){
    std::vector<uint8_t> rom(32768,0xea);
    for(unsigned i=0;i<program.size();++i)rom[i]=program[i];
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP18 synthetic CPU bus"));
    return c;
}
static Cipher7800CpuState state(Cipher7800Core* c){
    Cipher7800CpuState s{};s.struct_size=sizeof s;
    assert(cipher7800_cpu_state(c,&s));return s;
}
int main(){
    {
        auto*c=make({0x20,0x10,0x80,0xa9,0x42}); // JSR $8010; LDA #$42
        // Entire tail is NOP. Write RTS at $8010 using source ROM in make.
        cipher7800_destroy(c);
        std::vector<uint8_t>rom(32768,0xea);
        rom[0]=0x20;rom[1]=0x10;rom[2]=0x80;
        rom[3]=0xa9;rom[4]=0x42;rom[0x10]=0x60;
        rom[0x7ffc]=0;rom[0x7ffd]=0x80;
        c=cipher7800_create();assert(c);
        assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP18 JSR+RTS"));
        assert(cipher7800_step_instruction(c)==6);
        auto s=state(c);
        assert(s.pc==0x8010 && s.sp==0xfb);
        // Correct NMOS return address points to JSR's high operand byte.
        assert(cipher7800_debug_read(c,0x01fd)==0x80);
        assert(cipher7800_debug_read(c,0x01fc)==0x02);
        assert(cipher7800_step_instruction(c)==6);
        s=state(c);assert(s.pc==0x8003 && s.sp==0xfd);
        assert(cipher7800_step_instruction(c)==2);
        assert(state(c).a==0x42);
        cipher7800_destroy(c);
    }
    {
        auto*c=make({0x4c,0x84,0x02}); // JMP $0284 (RIOT INTIM)
        assert(cipher7800_step_instruction(c)==3);
        assert(state(c).pc==0x0284);
        // Make INTIM present opcode CLC and arm PA7 falling edge.
        cipher7800_debug_write(c,0x0295,0x19); // /8 first tick produces CLC
        cipher7800_debug_write(c,0x0281,0x80); // PA7 output
        cipher7800_debug_write(c,0x0280,0x00); // falling edge => PA7 flag
        assert(cipher7800_step_instruction(c)==3); // CLC + slow I/O read
        assert(state(c).pc==0x0285);
        // CLC's discarded fetch at the next PC has read INSTAT and cleared PA7.
        assert((cipher7800_debug_read(c,0x0285)&0x40u)==0);
        cipher7800_destroy(c);
    }
    {
        auto*c=make({0x4c,0x84,0x02});
        assert(cipher7800_step_instruction(c)==3);
        cipher7800_debug_write(c,0x0295,0x69); // /8 first tick produces PLA
        cipher7800_debug_write(c,0x0281,0x80);
        cipher7800_debug_write(c,0x0280,0x00);
        assert(cipher7800_step_instruction(c)==5); // PLA 4 plus 1 slow cycle
        assert((cipher7800_debug_read(c,0x0285)&0x40u)==0);
        cipher7800_destroy(c);
    }
    {
        // RTS executes out of RIOT INTIM. The extra fetch from the next
        // address must acknowledge PA7 INSTAT, while the return PC and
        // stack pointer still match the JSR instruction.
        std::vector<uint8_t> rom(32768,0xea);
        rom[0]=0x20;rom[1]=0x84;rom[2]=0x02; // JSR $0284
        rom[0x7ffc]=0;rom[0x7ffd]=0x80;
        auto*c=cipher7800_create();assert(c);
        assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP18 RTS discard"));
        assert(cipher7800_step_instruction(c)==6);
        cipher7800_debug_write(c,0x0295,0x61); // /8 first tick produces RTS
        cipher7800_debug_write(c,0x0281,0x80);
        cipher7800_debug_write(c,0x0280,0x00); // PA7 falling edge
        assert(cipher7800_step_instruction(c)==7); // 6 + 2 slow half cycles
        assert(state(c).pc==0x8003 && state(c).sp==0xfd);
        assert((cipher7800_debug_read(c,0x0285)&0x40u)==0);
        cipher7800_destroy(c);
    }
    std::puts("PASS CP18 JSR/RTS return and stack bus, implied CLC and PLA discarded I/O reads");
}
