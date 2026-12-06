// CP14: MARIA must not steal SALLY's seven fast clocks at scanline start.
// Synthetic 32 KiB ROM only; no external BIOS or retail game image.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core* c,unsigned a,unsigned v) {
    cipher7800_debug_write(c,uint16_t(a),uint8_t(v));
}
int main(){
    std::vector<uint8_t> rom(32768,0xea);
    const uint8_t code[]={0xa2,0x0f,0xa9,0x40,0x85,0x24,0xca,0xd0,0xfb,
                           0x85,0x3c,0x4c,0x0b,0x80};
    for(unsigned i=0;i<sizeof code;++i)rom[i]=code[i];
    rom[32764]=0;rom[32765]=0x80;
    auto* c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP14 early scanline CTRL"));
    // Only one 16-high zone, first line of sprite consists of color-1 pixels.
    w(c,0x2c,0x18);w(c,0x30,0x40);
    w(c,0x1840,0x0f);w(c,0x1841,0x18);w(c,0x1842,0x80);
    w(c,0x1880,0);w(c,0x1881,0x1f);w(c,0x1882,0x19);w(c,0x1883,0);
    w(c,0x1884,0);w(c,0x1885,0);w(c,0x1900,0x55);
    w(c,0x21,0x0f);
    w(c,0x2800,0x55); // first displayed raster uses DLL offset 15
    // The ROM raises CTRL.DMA in raster 15 *after* its preceding WSYNC,
    // but before the seven-cycle head-start finishes. Raster-15 DMA must
    // latch the DLL for raster 16 object fetch and raster 17 display; a raster-first DMA scheduler loses that line.
    cipher7800_step_frame(c);
    std::vector<uint32_t> fb(320u*240u);
    assert(cipher7800_copy_frame_argb(c,fb.data(),fb.size()));
    Cipher7800MariaLineTrace trace{};trace.struct_size=sizeof trace;
    assert(cipher7800_maria_line_trace(c,0,&trace));
    std::printf("CP14 first raster: DMA=%d headers=%u firstPixel=%08X PC=%04X\n",
                int(trace.dma_enabled),unsigned(trace.headers),fb[0],
                unsigned(cipher7800_debug_read(c,0x3c)));
    assert(trace.dma_enabled && trace.headers==1);
    assert(fb[0]!=0xff000000u);
    cipher7800_destroy(c);
    std::puts("PASS CP14 MARIA CPU head-start before raster-15 DLL latch");
}
