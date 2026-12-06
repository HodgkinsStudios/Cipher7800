// CP16: Explicit *generic* SuperGame board override for incomplete A78
// headers. Synthetic data only; never inspect title or patch private ROMs.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
int main(){
    assert(cipher7800_fixed_bank6_override(nullptr)==0);
    cipher7800_set_fixed_bank6_override(nullptr,1);
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_api_version()>=0x0001000bu);
    assert(cipher7800_fixed_bank6_override(c)==0);
    std::vector<uint8_t> data(128+8u*16384u,0xEA);
    std::fill(data.begin(),data.begin()+128u,0);
    data[0]=1;const char*magic="ATARI7800";for(unsigned i=0;i<9;++i)data[i+1]=uint8_t(magic[i]);
    const unsigned payload=8u*16384u;
    data[49]=uint8_t(payload>>24);data[50]=uint8_t(payload>>16);
    data[51]=uint8_t(payload>>8);data[52]=uint8_t(payload);
    data[54]=2; // Legacy SuperGame, no fixed $4000 bank flagged.
    data[55]=data[56]=1;
    auto put=[&](unsigned bank,unsigned offset,uint8_t v){data[128u+bank*16384u+offset]=v;};
    // Fixed last-bank reset vector points to a JMP into the optional bank6.
    put(7,0x3000,0x4c);put(7,0x3001,0x02);put(7,0x3002,0x40);
    put(7,0x3ffc,0x00);put(7,0x3ffd,0xf0);
    // If mapped, bank6 $4002 contains LDA #$5a; STA $42; JMP $4006.
    put(6,2,0xa9);put(6,3,0x5a);put(6,4,0x85);put(6,5,0x42);
    put(6,6,0x4c);put(6,7,0x06);put(6,8,0x40);
    assert(cipher7800_load_rom_bytes(c,data.data(),data.size(),"synthetic-8-bank-sg"));
    assert(cipher7800_mapper_supported(c));
    assert(cipher7800_bank6_policy(c)==2);
    assert(cipher7800_debug_read(c,0x4002)==0xa9); // Legacy auto default.
    cipher7800_set_bank6_policy(c,0);
    assert(cipher7800_debug_read(c,0x4002)==0xff); // Strict header-only open bus.
    assert(cipher7800_debug_read(c,0xc000)==0xea);
    cipher7800_set_fixed_bank6_override(c,1);
    assert(cipher7800_fixed_bank6_override(c)==1);
    assert(cipher7800_debug_read(c,0x4002)==0xa9);
    assert(cipher7800_debug_read(c,0x4003)==0x5a);
    cipher7800_debug_write(c,0x8000,4);
    assert(cipher7800_debug_read(c,0x4002)==0xa9); // No bank6 disturbance.
    cipher7800_reset(c); // Option survives reset.
    cipher7800_step_frame(c);
    assert(cipher7800_frame_count(c)==1);
    assert(cipher7800_debug_read(c,0x42)==0x5a); // Synthetic boot code ran.
    assert(cipher7800_fixed_bank6_override(c));
    assert(cipher7800_load_rom_bytes(c,data.data(),data.size(),"synthetic-reload"));
    assert(cipher7800_fixed_bank6_override(c));
    assert(cipher7800_debug_read(c,0x4002)==0xa9);
    cipher7800_set_fixed_bank6_override(c,0);
    assert(!cipher7800_fixed_bank6_override(c));
    assert(cipher7800_debug_read(c,0x4002)==0xff);
    // A78 header's explicit EXFIX option must work WITHOUT user override.
    data[54]=0x12;
    assert(cipher7800_load_rom_bytes(c,data.data(),data.size(),"explicit-exfix"));
    assert(cipher7800_debug_read(c,0x4002)==0xa9);
    // Explicit modern metadata must not be guessed in automatic mode.
    data[0]=4; data[64]=1; data[65]=0; data[54]=2;
    cipher7800_set_bank6_policy(c,2);
    assert(cipher7800_load_rom_bytes(c,data.data(),data.size(),"modern-explicit"));
    assert(cipher7800_debug_read(c,0x4002)==0xff);
    data[65]=5;
    assert(cipher7800_load_rom_bytes(c,data.data(),data.size(),"modern-exfix"));
    assert(cipher7800_debug_read(c,0x4002)==0xa9);
    cipher7800_set_bank6_policy(c,99);assert(cipher7800_bank6_policy(c)==2);
    cipher7800_destroy(c);
    std::puts("PASS CP16 generic bank6 override: legacy auto and strict mode, synthetic boot, reset, reload and EXFIX header");
}
