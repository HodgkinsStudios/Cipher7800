// CP12: Generic documented Atari 7800 Activision AB and Absolute hardware.
// Data is synthetic; no retail ROM or BIOS is embedded.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
static std::vector<uint8_t> image(unsigned banks,uint16_t type,unsigned ver,unsigned v4mapper){
    std::vector<uint8_t> b(128+size_t(banks)*0x4000u);
    b[0]=uint8_t(ver);for(unsigned i=0;i<9;++i)b[i+1]="ATARI7800"[i];
    const unsigned len=banks*0x4000u;
    b[49]=uint8_t(len>>24);b[50]=uint8_t(len>>16);b[51]=uint8_t(len>>8);b[52]=uint8_t(len);
    b[53]=uint8_t(type>>8);b[54]=uint8_t(type);b[64]=uint8_t(v4mapper);
    for(unsigned i=0;i<banks*2;++i)
        std::fill(b.begin()+128+i*0x2000u,b.begin()+128+(i+1)*0x2000u,uint8_t(0xa0+i));
    return b;
}
static uint8_t rd(Cipher7800Core* c,uint16_t a){return cipher7800_debug_read(c,a);}
static void wr(Cipher7800Core* c,uint16_t a,uint8_t v){cipher7800_debug_write(c,a,v);}
int main(){auto* c=cipher7800_create();assert(c);
    for(unsigned ver:{2u,4u}){
        auto b=image(8,0x0502,ver,2);
        assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"activision"));
        assert(cipher7800_mapper_supported(c));
        assert(rd(c,0x4000)==0xadu && rd(c,0x6000)==0xacu);
        assert(rd(c,0x8000)==0xafu && rd(c,0xe000)==0xaeu);
        assert(rd(c,0xa000)==0xa0u && rd(c,0xc000)==0xa1u);
        wr(c,0xff83,0);assert(rd(c,0xa000)==0xa6u && rd(c,0xdfff)==0xa7u);
        wr(c,0xff87,0);assert(rd(c,0xa000)==0xaeu);
        cipher7800_reset(c);assert(rd(c,0xa000)==0xa0u);
    }
    for(unsigned ver:{2u,4u}){
        auto b=image(4,0x0200,ver,3);
        assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"absolute"));
        assert(cipher7800_mapper_supported(c));
        assert(rd(c,0x4000)==0xa0u && rd(c,0x8000)==0xa4u && rd(c,0xe000)==0xa7u);
        wr(c,0x8000,2);assert(rd(c,0x4000)==0xa2u && rd(c,0x7fff)==0xa3u);
        wr(c,0x8000,7);assert(rd(c,0x4000)==0xa2u); // ignore unrecognized selector
        wr(c,0x8000,1);assert(rd(c,0x4000)==0xa0u);
    }
    auto bad=image(7,0x0100,2,0);
    assert(cipher7800_load_rom_bytes(c,bad.data(),bad.size(),"undersized"));
    assert(!cipher7800_mapper_supported(c));
    bad=image(8,0x0100|0x2000,2,0);
    assert(cipher7800_load_rom_bytes(c,bad.data(),bad.size(),"exotic"));
    assert(!cipher7800_mapper_supported(c));
    cipher7800_destroy(c);
    std::puts("PASS CP12 Activision AB 128K hotspot/bank windows, Absolute 64K, strict sizing & reset");
}
