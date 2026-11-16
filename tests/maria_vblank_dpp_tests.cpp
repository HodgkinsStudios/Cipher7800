// CP10 regression: DPPH/DPPL must latch after CPU writes during VBLANK.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core*c,unsigned addr,unsigned v){cipher7800_debug_write(c,uint16_t(addr),uint8_t(v));}
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(32768,0xea);
    // During VBLANK set DPP=$1840, DMA enabled, then loop. On CP09, the
    // DLL pointer was snapshotted before these writes and first screen
    // DMA would incorrectly fetch from $0000 instead of $1840.
    const unsigned char code[]={0xa9,0x18,0x8d,0x2c,0x00,
        0xa9,0x40,0x8d,0x30,0x00,0xa9,0x40,0x8d,0x3c,0x00,
        0x4c,0x0f,0x80};
    for(unsigned i=0;i<sizeof code;++i)rom[i]=code[i];
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"vblank-dpp-latch"));
    w(c,0x1840,0);w(c,0x1841,0x18);w(c,0x1842,0x80);
    w(c,0x1880,0);w(c,0x1881,0x1f);w(c,0x1882,0x19);
    w(c,0x1883,0);w(c,0x1884,0);w(c,0x1885,0);
    w(c,0x1900,0xff);w(c,0x23,0x0f);
    assert(cipher7800_debug_read(c,0x2c)==0);
    cipher7800_step_frame(c);
    std::vector<uint32_t> pixels(320u*240u);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;
    assert(cipher7800_maria_line_trace(c,0,&t));
    assert(t.display_list==0x1880 && t.headers==1);
    assert(pixels[0]==0xffffffffu && pixels[319]==0xff000000u);
    cipher7800_destroy(c);
    std::puts("PASS CP10 DPP VBLANK latch: CPU programs DLL before first DMA fetch");
}
