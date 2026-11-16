// CP13: genuine NMOS dummy bus reads on indexed writes must acknowledge RIOT.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <cstdint>
static Cipher7800Core* create(const std::vector<uint8_t>& code){
    std::vector<uint8_t> rom(32768,0xea);
    for(size_t i=0;i<code.size();++i)rom[i]=code[i];
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    Cipher7800Core* c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP13 bus")==1);
    return c;
}
static void pendingFall(Cipher7800Core* c){
    cipher7800_debug_write(c,0x284,0); // falling PA7, IRQ disabled
    cipher7800_set_inputs(c,0);
    cipher7800_set_inputs(c,uint16_t(1u<<3));
}
int main(){
    {
        // Base $02F8 + X=$8D crosses $0300. CPU writes $0385,
        // but its pre-write unfixed address $0285 reads RIOT INSTAT.
        auto* c=create({0xa2,0x8d,0xa9,0x55,0x9d,0xf8,0x02});
        assert(cipher7800_step_instruction(c)==2);
        assert(cipher7800_step_instruction(c)==2);
        pendingFall(c);
        assert(cipher7800_step_instruction(c)>=5);
        assert((cipher7800_debug_read(c,0x285)&0x40u)==0);
        cipher7800_destroy(c);
    }
    {
        // Indirect,Y stores likewise put the intermediate address on bus.
        auto* c=create({0xa0,0x8d,0xa9,0x77,0x91,0x40});
        cipher7800_debug_write(c,0x40,0xf8);cipher7800_debug_write(c,0x41,0x02);
        assert(cipher7800_step_instruction(c)==2);
        assert(cipher7800_step_instruction(c)==2);
        pendingFall(c);
        assert(cipher7800_step_instruction(c)>=6);
        assert((cipher7800_debug_read(c,0x285)&0x40u)==0);
        cipher7800_destroy(c);
    }
    puts("PASS CP13 indexed stores perform observable NMOS intermediate bus reads");
}
