#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void poke(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 rom[0]=0x4c;rom[1]=0;rom[2]=0x80;
 rom[0x100]=0xe6;rom[0x101]=0x40;rom[0x102]=0x40; // NMI: INC $40; RTI
 rom[0x7ffa]=0x00;rom[0x7ffb]=0x81;rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"maria-advanced"));
 poke(c,0x2c,0x18);poke(c,0x30,0x40);
 poke(c,0x1840,0x80);poke(c,0x1841,0x18);poke(c,0x1842,0x80);
 poke(c,0x1843,0x0f);poke(c,0x1844,0x18);poke(c,0x1845,0x90);
 // Extended indirect header: 0x60 = marker+IND, never write mode.
 poke(c,0x1880,0);poke(c,0x1881,0x60);poke(c,0x1882,0x19);
 poke(c,0x1883,0x1f);poke(c,0x1884,0);poke(c,0x1885,0);poke(c,0x1886,0);
 poke(c,0x1890,0);poke(c,0x1891,0); // second list is empty
 poke(c,0x1900,0x10); // character-map entry
 poke(c,0x1a10,0xe4);poke(c,0x1a11,0x1b); // two character bytes
 poke(c,0x34,0x1a);poke(c,0x21,0x3f);poke(c,0x22,0x6f);poke(c,0x23,0xaf);
 poke(c,0x3c,0x50); // DMA enabled + double-width characters + 160A
 cipher7800_step_frame(c);
 std::vector<uint32_t> frame(320u*240u);
 assert(cipher7800_copy_frame_argb(c,frame.data(),frame.size()));
 assert(frame[0]!=frame[2]);
 assert(frame[8]!=frame[10]);
 assert(cipher7800_debug_read(c,0x40)>0); // DLL zone NMI reached handler
 // 320B: palette-zero/palette-four 2-bit mode with 4 output pixels per byte.
 poke(c,0x1840,0);poke(c,0x1881,0xc0); // extended write mode
 poke(c,0x1882,0x19);poke(c,0x1883,0x1f);poke(c,0x1884,0);
 poke(c,0x1885,0);poke(c,0x1886,0);
 poke(c,0x1900,0x80);poke(c,0x3c,0x42);
 cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,frame.data(),frame.size()));
 assert(frame[0]!=frame[1]);
 // 320C: alternate 1-bit pixel color with in-byte palette selectors.
 poke(c,0x2a,0x6f);poke(c,0x1900,0xa8);poke(c,0x3c,0x43);
 cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,frame.data(),frame.size()));
 assert(frame[0]!=frame[1]);
 cipher7800_destroy(c);
 puts("PASS advanced MARIA: extended indirect+double characters, DLI IRQ, 320B, 320C");
}
