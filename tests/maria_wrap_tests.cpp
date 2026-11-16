// Horizontal MARIA coordinate counter wraps from 255 back to 0.
// Synthetic-only fixture, independent of user ROMs/BIOS.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
static std::vector<uint32_t> frame(Cipher7800Core* c){
    cipher7800_step_frame(c);
    std::vector<uint32_t> f(320u*240u);
    assert(cipher7800_copy_frame_argb(c,f.data(),f.size()));return f;
}
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"wrap-regression"));
 w(c,0x2c,0x18);w(c,0x30,0x40); // DLL at $1840
 w(c,0x1840,0);w(c,0x1841,0x18);w(c,0x1842,0x80);
 w(c,0x1843,0);w(c,0x1844,0x18);w(c,0x1845,0x90);
 w(c,0x1880,0);w(c,0x1881,0x1e);w(c,0x1882,0x19);w(c,0x1883,254); // 2 bytes at 254
 w(c,0x1884,0);w(c,0x1885,0);
 w(c,0x1890,0);w(c,0x1891,0);
 w(c,0x1900,0xff);w(c,0x1901,0xff);
 w(c,0x21,0x2e);w(c,0x22,0x7e);w(c,0x23,0xfe);
 w(c,0x3c,0x40);
 auto f=frame(c);const auto bg=f[319];
 // At H=254 there are 4 physical pixels before the H counter wraps,
 // followed by 12 at physical screen positions 0..11.
 for(int x=0;x<12;x++)assert(f[x]!=bg);
 assert(f[12]==bg && f[160]==bg && f[319]==bg);
 // The scanline after the first zone has no object, hence no ghost pixels.
 assert(f[320]==bg);
 // An object positioned wholly in the H=160..255 blank region is invisible.
 w(c,0x1883,180);f=frame(c);
 for(int x=0;x<320;x++)assert(f[x]==f[319]);
 cipher7800_destroy(c);
 std::puts("PASS MARIA H wrap: sprite crosses 255->0, offscreen fetch stays invisible");
}
