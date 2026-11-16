#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void poke(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
static std::vector<uint32_t> frame(Cipher7800Core* c){
    cipher7800_step_frame(c);
    std::vector<uint32_t> f(320u*240u);
    assert(cipher7800_copy_frame_argb(c,f.data(),f.size()));return f;
}
int main(){
    auto* c=cipher7800_create();assert(c);
    std::vector<uint8_t> r(32768,0xea);r[0]=0x4c;r[1]=0;r[2]=0x80;
    r[0x7ffc]=0;r[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,r.data(),r.size(),"cp06-write-mode"));
    poke(c,0x2c,0x18);poke(c,0x30,0x40);
    poke(c,0x1840,0);poke(c,0x1841,0x18);poke(c,0x1842,0x80);
    poke(c,0x1843,0x0f);poke(c,0x1844,0x18);poke(c,0x1845,0x90);
    poke(c,0x1880,0);poke(c,0x1881,0xc0);poke(c,0x1882,0x19);poke(c,0x1883,0x1f);poke(c,0x1884,0);
    poke(c,0x1885,0);poke(c,0x1886,0);
    poke(c,0x1890,0);poke(c,0x1891,0);
    poke(c,0x1900,0xff);
    poke(c,0x23,0xaf);poke(c,0x2f,0xdf); // P0C3 and P2C3
    poke(c,0x3c,0x40);
    auto f=frame(c);const auto bg=f[319];
    assert(f[0]!=bg && f[2]!=bg && f[4]==bg); // 160B 2-wide pixels
    // Switch to ordinary 4-byte header. No extended header is left to
    // reselect the write mode at the start of next frame.
    poke(c,0x1881,0x1f);poke(c,0x1882,0x19);poke(c,0x1883,0);poke(c,0x1884,0);poke(c,0x1885,0);
    f=frame(c);
    assert(f[0]!=bg && f[4]==bg); // remains in 160B, 4 output pixels/byte
    cipher7800_destroy(c);
    puts("PASS MARIA write mode: extended-header mode persists across frames");
}
