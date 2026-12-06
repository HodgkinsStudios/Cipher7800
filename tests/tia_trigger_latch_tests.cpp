// CP35: Stella Programmer's Guide section 12.2, 7800 INPTCTRL bit 3.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> bios(4096,0xea);assert(cipher7800_load_bios_bytes(c,bios.data(),bios.size()));
    auto read=[&](unsigned a){return cipher7800_debug_read(c,uint16_t(a))&0x80u;};
    auto write=[&](unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));};
    auto inputs=[&](unsigned v){cipher7800_set_inputs(c,uint16_t(v));};
    write(1,7); // lock native 7800 control, subsequent writes reach TIA VBLANK
    inputs(0);assert(read(12)&&read(13));
    write(1,0x40);inputs(1u<<4);inputs(0);assert(!read(12)&&read(13));
    write(0x101,0x40);assert(!read(12)&&read(13));
    inputs(1u<<11);inputs(0);assert(!read(12)&&!read(13));
    write(1,0);assert(read(12)&&read(13));
    inputs(1u<<5);write(1,0x40);inputs(0);assert(!read(12)&&read(13));
    write(1,0);inputs(1u<<5);assert(!read(12)&&read(13));inputs(0);assert(read(12)&&read(13));
    cipher7800_reset(c);assert(read(12)&&read(13));
    // INPTCTRL D3 disables 2-button wiring independently of RIOT DDR.
    write(1,0x0f);write(0x283,0x14);write(0x282,0);inputs((1u<<4)|(1u<<11));
    assert(!read(8)&&!read(11));assert(!read(12)&&!read(13));
    write(1,7); // locked; cannot override D3
    assert(!read(8)&&!read(11));
    cipher7800_reset(c);write(1,7);write(0x283,0x14);write(0x282,0);inputs((1u<<4)|(1u<<11));
    assert(read(8)&&read(11));
    cipher7800_destroy(c);std::puts("PASS CP35 TIA: independent trigger latches, VBLANK rearm, and INPTCTRL two-button disable/lock");
}
