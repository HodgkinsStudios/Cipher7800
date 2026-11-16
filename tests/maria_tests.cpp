// Synthetic, redistribution-safe MARIA scene through the public shared-library ABI.
#include "cipher7800/core_api.h"
#include <array>
#include <vector>
#include <cassert>
#include <cstdio>
static void put(Cipher7800Core* c,uint16_t addr,uint8_t v){cipher7800_debug_write(c,addr,v);}
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(0x8000,0xea);
    rom[0]=0x4c;rom[1]=0;rom[2]=0x80; // JMP $8000
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"synthetic-maria"));
    put(c,0x2c,0x18);put(c,0x30,0x40); // DLL at $1840
    put(c,0x1840,0x01);put(c,0x1841,0x18);put(c,0x1842,0x80); // zone height 2
    put(c,0x1843,0x00);put(c,0x1844,0x18);put(c,0x1845,0x90); // zone height 1
    put(c,0x1880,0x00);put(c,0x1881,0x1f);put(c,0x1882,0x19);put(c,0x1883,0x00);
    put(c,0x1884,0x00);put(c,0x1885,0x00); // end marker
    put(c,0x1890,0x00);put(c,0x1891,0x1f);put(c,0x1892,0x19);put(c,0x1893,0x01);
    put(c,0x1894,0);put(c,0x1895,0);
    put(c,0x1900,0x1b);put(c,0x1a00,0xe4); // zone offset 0/1
    put(c,0x20,0x00);put(c,0x21,0x2f);put(c,0x22,0x6f);put(c,0x23,0xbf);
    put(c,0x3c,0x40); // DMA normal, 160A
    cipher7800_step_frame(c);
    std::vector<uint32_t> pixels(size_t(cipher7800_frame_width())*cipher7800_frame_height());
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    const size_t w=cipher7800_frame_width();
    // Zone 1 raster 16 offset1 is reverse graphic byte at $1a00, four colors.
    assert(pixels[0] != pixels[2]);
    assert(pixels[2] != pixels[4]);
    // The next raster uses the SAME display list but offset0, different pixel order.
    assert(pixels[w+2]!=pixels[2]);
    // Next zone moves first colored pixel to x=2 in the third raster.
    assert(pixels[w*2]==pixels[w]);
    assert(pixels[w*2+4]!=pixels[w*2]);
    // 160B extended header uses bit order [3,2,7,6] / [1,0,5,4].
    put(c,0x1840,0);put(c,0x1841,0x18);put(c,0x1842,0x80);
    put(c,0x1880,0);put(c,0x1881,0xc0);put(c,0x1882,0x19);
    put(c,0x1883,0x1f);put(c,0x1884,0);put(c,0x1885,0);put(c,0x1886,0);
    put(c,0x1900,0x60); // 160B: left 1, right 2 (different palettes)
    cipher7800_step_frame(c);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]!=pixels[2]);
    // 320A is one bit per pixel: first pixel on, next off.
    put(c,0x1881,0x1f);put(c,0x1882,0x19);put(c,0x1883,0);
    put(c,0x1884,0);put(c,0x1885,0);put(c,0x1900,0x80);
    put(c,0x3c,0x43);
    cipher7800_step_frame(c);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]!=pixels[1]);
    assert(pixels[1]==pixels[2]);
    // DMA off => background fill only, not a permanent synthetic picture.
    put(c,0x3c,0x60);cipher7800_step_frame(c);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]==pixels[2]&&pixels[w+2]==pixels[2]);
    cipher7800_destroy(c);
    puts("PASS MARIA: DLL zones, offset rasters, 160A, 160B bit order, 320A, palettes, DMA disable");
}
