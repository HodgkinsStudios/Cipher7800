#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
namespace {
Cipher7800CpuState state(Cipher7800Core* c){Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));return s;}
void put(Cipher7800Core* c,uint16_t addr,std::initializer_list<uint8_t> b){for(uint8_t v:b)cipher7800_debug_write(c,addr++,v);}
}
int main(){
    auto* c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(32768,0xea);rom[32764]=0;rom[32765]=0x18;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CPU fixture"));
    put(c,0x1800,{0xf8,0x18,0xa9,0x45,0x69,0x55,0xe9,0x01,0xd8});
    assert(cipher7800_step_instruction(c)==2); // SED
    assert(cipher7800_step_instruction(c)==2); // CLC
    assert(cipher7800_step_instruction(c)==2); // LDA 45
    assert(cipher7800_step_instruction(c)==2); // ADC 55 in packed BCD
    auto s=state(c);assert(s.a==0x00);assert((s.status&1)!=0);assert((s.status&0x80)!=0);assert((s.status&2)==0);
    assert(cipher7800_step_instruction(c)==2); // SBC 01 in packed BCD, carry was set
    s=state(c);assert(s.a==0x99);assert((s.status&1)==0);
    cipher7800_reset(c);
    put(c,0x1800,{0xa2,0x01,0xbd,0xff,0x19});
    cipher7800_debug_write(c,0x1a00,0x7a);
    assert(cipher7800_step_instruction(c)==2);
    assert(cipher7800_step_instruction(c)==5); // absolute,X crosses page
    assert(state(c).a==0x7a);
    cipher7800_reset(c);
    put(c,0x1800,{0x4c,0x00,0x19}); // JMP 1900
    put(c,0x1900,{0xd0,0xfc}); // BNE -4 to 18FE: taken and page crossed
    assert(cipher7800_step_instruction(c)==3);
    assert(cipher7800_step_instruction(c)==4);
    assert(state(c).pc==0x18fe);
    // Visual6502 decimal ADC vectors, including invalid BCD digits.
    struct Case { uint8_t a,b,c,result,flags; };
    const Case cases[]={
        {0x00,0x00,0,0x00,0x02},{0x79,0x00,1,0x80,0xc0},
        {0x24,0x56,0,0x80,0xc0},{0x93,0x82,0,0x75,0x41},
        {0x89,0x76,0,0x65,0x01},{0x89,0x76,1,0x66,0x03},
        {0x80,0xf0,0,0xd0,0x41},{0x80,0xfa,0,0xe0,0x81},
        {0x2f,0x4f,0,0x74,0x00},{0x6f,0x00,1,0x76,0x00}};
    for(const auto& v:cases){
        cipher7800_reset(c);
        put(c,0x1800,{0xf8,uint8_t(v.c?0x38:0x18),0xa9,v.a,0x69,v.b});
        for(int i=0;i<4;++i)assert(cipher7800_step_instruction(c)==2);
        const auto r=state(c);assert(r.a==v.result);assert((r.status&0xc3)==v.flags);
    }
    cipher7800_destroy(c);
    std::cout<<"PASS CPU decimal mode, indexed-read page penalty, taken branch page penalty\n";
}
