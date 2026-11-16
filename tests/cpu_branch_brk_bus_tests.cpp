// CP14 regression: NMOS branch page crossing and BRK padding fetch.
// Uses only synthetic memory-backed 6502 code.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static Cipher7800Core* rom(const std::vector<std::pair<unsigned,uint8_t>>& writes,uint16_t reset){
    std::vector<uint8_t> b(32768,0xea);
    for(auto [address,value]:writes){assert(address>=0x8000u);b[address-0x8000u]=value;}
    b[0x7ffc]=uint8_t(reset);b[0x7ffd]=uint8_t(reset>>8);
    b[0x7ffe]=0;b[0x7fff]=0x81;
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"CP14 branch BRK"));
    return c;
}
static uint16_t pc(Cipher7800Core*c){
    Cipher7800CpuState s{};s.struct_size=sizeof s;
    assert(cipher7800_cpu_state(c,&s));return s.pc;
}
int main(){
    // Branch from $80FE, with PC after displacement=$8100, targets
    // $80FF: the page-cross penalty is an actual unfixed-address bus read.
    auto*c=rom({{0x80fe,0xd0},{0x80ff,0xff}},0x80fe); // BNE -1: target 80FF
    assert(cipher7800_step_instruction(c)==4);
    assert(pc(c)==0x80ff);
    cipher7800_destroy(c);
    // Untaken branch does not incur bus access/cycle penalties.
    c=rom({{0x8000,0xa9},{0x8001,0}, // LDA #0 sets Z
           {0x8002,0xd0},{0x8003,0x10}},0x8000);
    assert(cipher7800_step_instruction(c)==2);
    assert(cipher7800_step_instruction(c)==2);
    assert(pc(c)==0x8004);
    cipher7800_destroy(c);
    // BRK consumes a padding byte and pushes PC+2, RTI returns there.
    c=rom({{0x8000,0x00},{0x8001,0x5a},{0x8002,0xa9},
           {0x8003,0x7d},{0x8100,0x40}},0x8000);
    assert(cipher7800_step_instruction(c)==7);
    assert(pc(c)==0x8100);
    assert(cipher7800_step_instruction(c)==6);
    assert(pc(c)==0x8002);
    assert(cipher7800_step_instruction(c)==2);
    assert(pc(c)==0x8004);
    cipher7800_destroy(c);
    puts("PASS CP14 NMOS branch page-cycle and BRK padding/RTI return semantics");
}
