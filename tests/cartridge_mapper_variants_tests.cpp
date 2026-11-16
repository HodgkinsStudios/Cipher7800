// CP09 cartridge mapping regression: synthetic payloads, no commercial ROMs.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
static std::vector<uint8_t> cart(unsigned banks,unsigned type,unsigned mapper,unsigned opt,unsigned version=4){
    std::vector<uint8_t> bytes(128+size_t(banks)*0x4000,0);
    bytes[0]=uint8_t(version);
    const char* magic="ATARI7800";
    for(unsigned j=0;j<9;j++)bytes[1+j]=magic[j];
    const unsigned length=banks*0x4000;
    bytes[49]=uint8_t(length>>24);bytes[50]=uint8_t(length>>16);
    bytes[51]=uint8_t(length>>8);bytes[52]=uint8_t(length);
    bytes[53]=uint8_t(type>>8);bytes[54]=uint8_t(type);
    bytes[55]=bytes[56]=1;
    bytes[64]=uint8_t(mapper);bytes[65]=uint8_t(opt);
    for(unsigned i=0;i<banks;i++)
        std::fill(bytes.begin()+128+i*0x4000,bytes.begin()+128+(i+1)*0x4000,uint8_t(0x70+i));
    // Synthetic NOP sequence / vector to avoid accidental CPU failure.
    bytes[128+(banks-1)*0x4000+0x3ffc]=0;
    bytes[128+(banks-1)*0x4000+0x3ffd]=0xc0;
    return bytes;
}
static void load(Cipher7800Core* c,const std::vector<uint8_t>& b,bool supported){
    assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"synthetic-mapping"));
    assert(bool(cipher7800_mapper_supported(c))==supported);
}
static uint8_t get(Cipher7800Core* c,unsigned a){return cipher7800_debug_read(c,uint16_t(a));}
static void put(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
int main(){
    auto* c=cipher7800_create();assert(c);
    // v3 48KiB fixed linear ROM $4000-$FFFF, no POKEY.
    load(c,cart(3,8,0,0,3),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x72);
    // v4 32KiB linear + 16KiB cartridge RAM at $4000.
    load(c,cart(2,0,0,1),true);
    assert(get(c,0x4000)==0 && get(c,0x8000)==0x70);
    put(c,0x4000,0x5a);put(c,0x7fff,0xac);
    assert(get(c,0x4000)==0x5a && get(c,0x7fff)==0xac);
    cipher7800_reset(c);assert(get(c,0x4000)==0);
    // v4 SuperGame + RAM: bank switching must not corrupt the RAM.
    load(c,cart(4,2,1,1),true);
    put(c,0x4000,0x32);put(c,0x8000,1);
    assert(get(c,0x4000)==0x32 && get(c,0x8000)==0x71 && get(c,0xc000)==0x73);
    // v4 SuperGame EXFIX: next-to-last bank at $4000, fixed last at $C000.
    load(c,cart(4,2,1,5),true);
    assert(get(c,0x4000)==0x72 && get(c,0xc000)==0x73);
    put(c,0x8000,1);assert(get(c,0x8000)==0x71);
    // v3 SuperGame + ROM at $4000: 144KiB = one extra ROM + eight SG banks.
    load(c,cart(9,2|8,0,0,3),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x78);
    put(c,0x8000,3);assert(get(c,0x8000)==0x74 && get(c,0x4000)==0x70);
    // Physical SuperGame bank select includes the fixed-last bank as a
    // readable bank in the switchable $8000 window, not modulo (N-1).
    load(c,cart(4,2,1,0),true);
    put(c,0x8000,3);assert(get(c,0x8000)==0x73 && get(c,0xc000)==0x73);
    put(c,0x8000,7);assert(get(c,0x8000)==0x73); // 64K board mirrors 2 select lines
    // v4 equivalent, explicit EXROM option.
    load(c,cart(9,2,1,4),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x78);
    // Unsupported mapper/audio cannot pretend to be a playable cartridge.
    auto unsupported=cart(4,2,1,0);
    unsupported[66]=1; // CP11: POKEY@440 is implemented
    load(c,unsupported,true);
    unsupported=cart(4,2,1,0);
    unsupported[65]=0x80; // banksets
    load(c,unsupported,false);
    unsupported=cart(4,2,2,0);
    load(c,unsupported,false); // Activision, not implemented
    unsupported=cart(4,2|1,0,0,3);
    load(c,unsupported,true); // CP11: v3 POKEY@4000 register + audio subsystem
    cipher7800_destroy(c);
    std::puts("PASS CP09 cartridge: linear 48K, linear RAM, SG RAM/EXFIX/EXROM, unsupported boards rejected");
}
