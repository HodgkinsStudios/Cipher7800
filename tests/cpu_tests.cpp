#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <unistd.h>
namespace fs=std::filesystem;
int main(){
    auto* c=cipher7800_create();assert(c);
    const fs::path romPath=fs::temp_directory_path()/("cipher7800_cpu_test_"+std::to_string(getpid())+".bin");
    std::vector<uint8_t> rom(32768,0xea);
    rom[32764]=0x00;rom[32765]=0x18; // reset vector points to system RAM at $1800
    rom[32766]=0x00;rom[32767]=0x19; // IRQ/BRK vector at $1900
    rom[32762]=0x00;rom[32763]=0x19; // NMI vector
    {std::ofstream f(romPath,std::ios::binary);f.write((const char*)rom.data(),rom.size());}
    assert(cipher7800_load_rom(c,romPath.c_str()));
    // Instruction program in real 7800 RAM:
    // LDA #10; TAX; INX; STX $2000; ADC #$22; SEC; SBC #2; CMP #$30;
    // BEQ to LDA #$5A; PHA; LDA #0; PLA; BRK; [padding]; ...
    std::vector<uint8_t> prg={0xa9,0x10,0xaa,0xe8,0x8e,0x00,0x20,
        0x69,0x22,0x38,0xe9,0x02,0xc9,0x30,0xf0,0x02,
        0xa9,0x00,0xa9,0x5a,0x48,0xa9,0x00,0x68,0x00,0xea,0xea};
    for(size_t i=0;i<prg.size();++i)cipher7800_debug_write(c,uint16_t(0x1800+i),prg[i]);
    cipher7800_debug_write(c,0x1900,0x40); // RTI
    auto step=[&](unsigned expected){const unsigned got=cipher7800_step_instruction(c);if(got!=expected){std::cerr<<"Expected "<<expected<<" CPU clocks, got "<<got<<"\n";}assert(got==expected);};
    step(2);step(2);step(2);step(4);assert(cipher7800_debug_read(c,0x2000)==0x11);
    step(2);step(2);step(2);step(2);step(3); // branch taken, no page crossing
    Cipher7800CpuState s{};s.struct_size=sizeof(s);assert(cipher7800_cpu_state(c,&s));if(s.pc!=0x1812)std::cerr<<"branch pc="<<std::hex<<s.pc<<" status="<<int(s.status)<<" a="<<int(s.a)<<"\n";assert(s.pc==0x1812);
    step(2);step(3);step(2);step(4);step(7);assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x1900);
    step(6);assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x181a&&s.a==0x5a);
    // JMP ($18FF) emulates the original 6502 pointer page wrapping bug.
    cipher7800_debug_write(c,0x181a,0x6c);cipher7800_debug_write(c,0x181b,0xff);cipher7800_debug_write(c,0x181c,0x18);
    cipher7800_debug_write(c,0x18ff,0x78);cipher7800_debug_write(c,0x1800,0x56);
    step(5);assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x5678);
    // Unsupported opcode must halt instead of silently executing as NOP.
    cipher7800_reset(c);
    cipher7800_debug_write(c,0x1800,0x02);
    assert(cipher7800_step_instruction(c)==0);assert(cipher7800_cpu_state(c,&s));assert(s.halted&&s.illegal_opcode==0x02);
    fs::remove(romPath);cipher7800_destroy(c);
    std::cout<<"PASS CPU: arithmetic, transfers, RAM writes, branches, stack, BRK/RTI, JMP indirect quirk, unknown opcodes\n";
}
