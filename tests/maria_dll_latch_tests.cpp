// Atari 7800 Software Guide: the DLI bit refers to DMA shutdown on the
// previous zone's final line; the next DLL entry is latched during shutdown.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
static void put(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,a,v);}
static void run(bool pal){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(128+32768,0);
    rom[0]=3;const char magic[]="ATARI7800";std::copy(magic,magic+9,rom.begin()+1);
    rom[51]=0x80;rom[57]=pal?1:0;
    size_t code=128;
    rom[code]=0x4c;rom[code+1]=0;rom[code+2]=0x80;
    // NMI: alter palette 1 and the already-latched DLL entry in RAM.
    // The latter must not replace the display list for the current zone.
    unsigned entry=0x1840+(pal?6:0);
    unsigned target=entry+5;
    const uint8_t handler[]={0xa9,0x6f,0x85,0x21,0xa9,0xc0,0x8d,uint8_t(target),uint8_t(target>>8),0x40};
    std::copy(std::begin(handler),std::end(handler),rom.begin()+code+0x100);
    rom[code+0x7ffa]=0;rom[code+0x7ffb]=0x81;
    rom[code+0x7ffc]=0;rom[code+0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"DLI latch fixture"));
    put(c,0x2c,0x18);put(c,0x30,0x40);put(c,0x21,0x2f);
    // 25 extra PAL DMA rasters precede the safe-area viewport.
    if(pal){put(c,0x1840,15);put(c,0x1841,0x18);put(c,0x1842,0xc0);put(c,0x1843,8);put(c,0x1844,0x18);put(c,0x1845,0xc0);}
    put(c,entry,0);put(c,entry+1,0x18);put(c,entry+2,0x80);
    put(c,entry+3,0x80);put(c,entry+4,0x18);put(c,entry+5,0x80);
    put(c,entry+6,15);put(c,entry+7,0x18);put(c,entry+8,0xc0);
    put(c,0x1880,0);put(c,0x1881,0x1f);put(c,0x1882,0x19);put(c,0x1883,0);
    put(c,0x1884,0);put(c,0x1885,0);put(c,0x1900,0x55);
    put(c,0x3c,0x40);
    cipher7800_step_frame(c);
    std::vector<uint32_t> p(320*240);assert(cipher7800_copy_frame_argb(c,p.data(),p.size()));
    assert(cipher7800_debug_read(c,target)==0xc0); // handler executed
    assert(p[0]!=p[319] && p[320]!=p[639]);
    assert(p[0]==p[320]); // both lines reflect the earlier DLI palette update
    assert(p[640]==p[959]); // third zone blank
    Cipher7800MariaLineDetail line{};line.struct_size=sizeof(line);
    assert(cipher7800_maria_line_detail(c,1,&line));
    assert(line.new_zone && line.dll_entry_address==entry+3 && line.display_list_start==0x1880);
    cipher7800_destroy(c);
}
int main(){run(false);run(true);puts("PASS CP31 MARIA: NTSC/PAL previous-zone DLI and latched DLL entry");}
