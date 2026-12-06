// CP37: 7800 Software Guide section 6: native-mode RAM gating, overlapping
// TIA address decode, write lock, independent HALT enable and BIOS bypass.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea),bios(4096,0xea);
 rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
 bios[0]=0x4c;bios[1]=0;bios[2]=0xf0;bios[4092]=0;bios[4093]=0xf0;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"INPTCTRL mode"));
 assert(cipher7800_load_bios_bytes(c,bios.data(),bios.size()));
 auto r=[&](uint16_t a){return cipher7800_debug_read(c,a);};
 auto w=[&](uint16_t a,uint8_t v){cipher7800_debug_write(c,a,v);};
 auto stats=[&](){Cipher7800FrameTiming s{};s.struct_size=sizeof s;assert(cipher7800_frame_timing(c,&s));return s;};
 // At power-on only RIOT memory is active, and MARIA writes cannot
 // configure the native graphics registers. RIOT zero/stack aliases share RAM.
 w(0x80,0x69);assert(r(0x180)==0x69&&r(0x480)==0x69);
 w(0x1800,0x91);w(0x3c,0x40);
 assert(r(0x1800)!=0x91);
 // First control write through the TIA mirror enables native RAM.
 w(0x101,2);assert(r(0x80)==0&&r(0x480)==0x69);assert(r(0x1800)==0);
 w(0x40,0x23);w(0x140,0x45);
 assert(r(0x240)==0x23&&r(0x340)==0x45);
 w(0x245,0x89);assert(r(0x2045)==0x89);
 w(0x345,0x67);assert(r(0x2145)==0x67);
 w(0x2c,0x18);w(0x30,0x40);w(0x1840,15);w(0x1841,0x18);w(0x1842,0x80);
 w(0x1880,0);w(0x1881,0);w(0x3c,0x40);
 cipher7800_step_frame(c);assert(stats().maria_stolen_slots==0);
 // Second write enables HALT, and locks native mode with the BIOS still visible.
 w(0x005,3);cipher7800_step_frame(c);assert(stats().maria_stolen_slots>0);
 w(1,0x0d);assert(r(0x40)==0x23&&r(0x1840)==15&&r(0xfffd)==0xf0);
 // Power-on reset unlocks; BIOS bypass explicitly starts native and locked.
 cipher7800_reset(c);assert(r(0x80)==0&&r(0xfffd)==0xf0);
 cipher7800_set_bios_enabled(c,0);assert(r(0xfffd)==0x80);w(0x1800,0x11);w(1,0);
 assert(r(0x1800)==0x11&&r(0xfffd)==0x80);
 cipher7800_destroy(c);puts("PASS CP37: real BIOS INPTCTRL/RAM mode, two-write HALT gate, lock, RIOT aliases, direct-native bypass");
}
