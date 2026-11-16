// Regression for CP06 indirect-mode character-map addressing and mode lifetime.
// Synthetic buffers only; no third-party ROM or BIOS data required.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void write(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
static std::vector<uint32_t> frame(Cipher7800Core* c){
    cipher7800_step_frame(c);
    std::vector<uint32_t> pixels(320u*240u);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    return pixels;
}
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> r(32768,0xea);
    r[0]=0x4c;r[1]=0;r[2]=0x80;
    r[0x7ffc]=0;r[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,r.data(),r.size(),"cp06-indirect-regression"));
    // Two-raster zone. The map is at $1950 on BOTH scanlines.
    // The character pixels are at CHARBASE+OFFSET, so row 1: $1B10;
    // row 2: $1A10. Deliberate zeros at the *wrong* old map address
    // $1A50 guarantee this regression fails if the offset leaks to map DMA.
    write(c,0x2c,0x18);write(c,0x30,0x40);
    write(c,0x1840,0x01);write(c,0x1841,0x18);write(c,0x1842,0x80);
    write(c,0x1843,0x0f);write(c,0x1844,0x18);write(c,0x1845,0x90);
    write(c,0x1880,0x50);write(c,0x1881,0x60);write(c,0x1882,0x19);
    write(c,0x1883,0x1f);write(c,0x1884,0x00);write(c,0x1885,0);write(c,0x1886,0);
    write(c,0x1890,0);write(c,0x1891,0);
    write(c,0x1950,0x10);write(c,0x1a50,0x00);
    write(c,0x1a10,0x30); // second raster: second pixel on
    write(c,0x1b10,0xc0); // first raster: first pixel on
    write(c,0x34,0x1a);write(c,0x23,0xaf);
    write(c,0x3c,0x40);
    auto pixels=frame(c);
    Cipher7800MariaLineTrace row0{},row1{};
    row0.struct_size=sizeof row0;row1.struct_size=sizeof row1;
    assert(cipher7800_maria_line_trace(c,0,&row0));
    assert(cipher7800_maria_line_trace(c,1,&row1));
    assert(row0.character_map==0x1950 && row1.character_map==0x1950);
    assert(row0.character_map_reads==1 && row1.character_map_reads==1);
    assert(row0.character_graphics_reads==1 && row1.character_graphics_reads==1);
    assert(row0.zone_offset==1 && row1.zone_offset==0);
    assert(row0.occupied_pixels==2 && row1.occupied_pixels==2);
    assert(!cipher7800_maria_line_trace(c,240,&row0));
    assert(!cipher7800_maria_line_trace(nullptr,0,&row0));
    assert(pixels[0]!=pixels[319]);
    assert(pixels[2]==pixels[319]);
    assert(pixels[320]==pixels[319]);
    assert(pixels[322]!=pixels[319]);
    // Changing only graphics data, and not the fixed map, changes the
    // second line. This also verifies display-buffer reuse per new frame.
    write(c,0x1a10,0xc0);
    pixels=frame(c);
    assert(pixels[320]!=pixels[319]);
    assert(pixels[322]==pixels[319]);
    cipher7800_destroy(c);
    puts("PASS MARIA character map: fixed map pointer, character-raster offset, page transition, frame persistence");
}
