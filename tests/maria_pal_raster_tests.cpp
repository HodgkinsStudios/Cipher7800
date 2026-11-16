// CP10: Region-aware MARIA active raster range + 240-line PAL safe-area viewport.
// Completely synthetic .a78 image in memory; no copyrighted game contents.
#include "cipher7800/core_api.h"
#include <cassert>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core*c,unsigned addr,unsigned v){cipher7800_debug_write(c,uint16_t(addr),uint8_t(v));}
static void boot(Cipher7800Core*c,bool pal){
    std::vector<uint8_t> bytes(128+32768,0);
    std::fill(bytes.begin()+128,bytes.end(),0xea);
    bytes[0]=3;
    const char* magic="ATARI7800";
    for(unsigned i=0;i<9;++i)bytes[1+i]=uint8_t(magic[i]);
    bytes[51]=0x80;bytes[57]=pal?1:0;
    bytes[128]=0x4c;bytes[129]=0;bytes[130]=0x80;
    bytes[128+0x7ffc]=0;bytes[128+0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,bytes.data(),bytes.size(),"synthetic-pal-crop"));
    w(c,0x2c,0x18);w(c,0x30,0x40);
    // 300 single-raster zones, all sharing one graphic. The full PAL
    // hardware-active area extends from raster 16 through raster 308.
    for(unsigned i=0;i<300;++i){
        w(c,0x1840+3*i,0);
        w(c,0x1840+3*i+1,0x1c);
        w(c,0x1840+3*i+2,0x00);
    }
    w(c,0x1c00,0);w(c,0x1c01,0x1f);
    w(c,0x1c02,0x1d);w(c,0x1c03,0);
    w(c,0x1c04,0);w(c,0x1c05,0);
    w(c,0x1d00,0xff);w(c,0x23,0x0f);
    w(c,0x3c,0x40);
}
static uint64_t test(bool pal){
    auto*c=cipher7800_create();assert(c);boot(c,pal);
    cipher7800_step_frame(c);
    std::vector<uint32_t> pixels(320u*240u);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]==0xffffffffu && pixels[319]==0xff000000u);
    assert(pixels[239u*320u]==0xffffffffu);
    Cipher7800MariaLineTrace first{};first.struct_size=sizeof first;
    Cipher7800MariaLineTrace last{};last.struct_size=sizeof last;
    assert(cipher7800_maria_line_trace(c,0,&first));
    assert(cipher7800_maria_line_trace(c,239,&last));
    assert(first.raster==(pal?41u:16u));
    assert(last.raster==(pal?280u:255u));
    assert(first.headers==1 && last.headers==1);
    Cipher7800FrameTiming t{};t.struct_size=sizeof t;
    assert(cipher7800_frame_timing(c,&t) && t.rasters==(pal?313u:263u));
    Cipher7800MariaStats stats{};stats.struct_size=sizeof stats;
    assert(cipher7800_maria_stats(c,&stats));
    const uint64_t cycles=stats.maria_dma_clocks;
    cipher7800_destroy(c);
    return cycles;
}
int main(){
    const auto ntsc=test(false),pal=test(true);
    assert(pal>ntsc+1000); // PAL DMA stays active for its 50 extra scanlines.
    std::printf("PASS CP10 PAL MARIA: NTSC_DMA=%llu PAL_DMA=%llu, region-specific raster 240-line viewport\n",(unsigned long long)ntsc,(unsigned long long)pal);
}
