// CP16: Historical POKEY@4000 PCB wires A0..A3 to POKEY registers and
// mirrors every 16-byte register block through the full $4000-$7FFF window.
// No private ROM bytes and no audible compatibility assumptions.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static std::vector<uint8_t> rom(unsigned ver,unsigned type,unsigned audio){
    std::vector<uint8_t>b(128+32768,0xea);
    std::fill(b.begin(),b.begin()+128,0);b[0]=uint8_t(ver);
    const char* magic="ATARI7800";for(unsigned i=0;i<9;++i)b[i+1]=uint8_t(magic[i]);
    b[51]=0x80;b[53]=uint8_t(type>>8);b[54]=uint8_t(type);
    b[55]=b[56]=1;b[66]=uint8_t(audio);
    b[128+0x7ffc]=0;b[128+0x7ffd]=0x80;
    b[128]=0x4c;b[129]=0;b[130]=0x80;
    return b;
}
int main(){
    auto*c=cipher7800_create();assert(c);
    for(unsigned ver:{1u,4u}){
        const auto b=rom(ver,ver<4u?1u:0u,ver>=4u?5u:0u);
        assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"synthetic-pokey-mirror"));
        assert(cipher7800_mapper_supported(c));
        const auto rng=cipher7800_debug_read(c,0x400a);
        for(uint16_t region:{uint16_t(0x4000),uint16_t(0x4200),uint16_t(0x5ff0),uint16_t(0x7ff0)}){
            assert(cipher7800_debug_read(c,uint16_t(region+10))==rng);
        }
        cipher7800_debug_write(c,0x5ff1,0x1f); // AUDC0 volume-only via mirror
        cipher7800_debug_write(c,0x7003,0x1f); // AUDC1 via another mirror
        cipher7800_step_frame(c);
        assert(cipher7800_frame_count(c)==1);
        assert(cipher7800_debug_read(c,0x500a)==cipher7800_debug_read(c,0x700a));
        // A different ROM type has no POKEY and must not route to its registers.
        const auto plain=rom(ver,0,0);
        assert(cipher7800_load_rom_bytes(c,plain.data(),plain.size(),"synthetic-plain"));
        assert(cipher7800_mapper_supported(c));
        assert(cipher7800_debug_read(c,0x500a)==0xff);
    }
    cipher7800_destroy(c);
    std::puts("PASS CP16 POKEY@4000 mirrored over all $4000-$7FFF in legacy/v4 boards");
}
