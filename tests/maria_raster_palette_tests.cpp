// CP38: visible palette writes must not recolor already displayed pixels.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 const uint8_t prologue[]={0xa2,17,0x85,0x24,0xca,0xd0,0xfb};
 unsigned p=0;for(auto b:prologue)rom[p++]=b;
 for(unsigned i=0;i<20;++i)rom[p++]=0xea;
 rom[p++]=0xa9;rom[p++]=4;rom[p++]=0x85;rom[p++]=0x20;
 unsigned loop=p;rom[p++]=0x4c;rom[p++]=uint8_t(loop);rom[p++]=0x80;
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"Raster palette split"));
 cipher7800_debug_write(c,0x20,0x0f);
 cipher7800_step_frame(c);
 std::vector<uint32_t> fb(320u*240u);assert(cipher7800_copy_frame_argb(c,fb.data(),fb.size()));
 // Four clocks DEX/BNE, forty NOP clocks, two LDA and three STA.
 // 49*4 - 134 = 62 visible pixels before the write becomes effective.
 for(unsigned x=0;x<320;++x)assert(fb[x]==(x<62?0xffffffffu:0xff444444u));
 assert(fb[320]==0xff444444u);
 cipher7800_destroy(c);puts("PASS CP38: mid-raster BACKGRND write affects only subsequent pixels");
}
