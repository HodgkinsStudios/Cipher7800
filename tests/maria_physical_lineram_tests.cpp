// CP10: MARIA's 160x5 physical line buffers and 320 output read modes.
// Entirely synthetic; compares register-select masks independent of RGB LUT.
#include "cipher7800/core_api.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>
static void w(Cipher7800Core*c,unsigned addr,unsigned val){cipher7800_debug_write(c,uint16_t(addr),uint8_t(val));}
static std::vector<uint32_t> frame(Cipher7800Core*c){
    cipher7800_step_frame(c);std::vector<uint32_t> pix(320u*240u);
    assert(cipher7800_copy_frame_argb(c,pix.data(),pix.size()));return pix;
}
static Cipher7800Core* fixture(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(32768,0xea);
    rom[0]=0x4c;rom[1]=0;rom[2]=0x80;
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"cp10-physical-line-ram"));
    w(c,0x2c,0x18);w(c,0x30,0x40);
    w(c,0x1840,0);w(c,0x1841,0x18);w(c,0x1842,0x80);
    // Cover the remaining visible raster with empty 16-line zones so
    // long exhaustive fixtures never treat graphics bytes as DLL flags.
    for(unsigned z=0;z<16;++z){w(c,0x1843+3*z,15);w(c,0x1844+3*z,0x18);w(c,0x1845+3*z,0x90);}
    w(c,0x1890,0);w(c,0x1891,0);
    w(c,0x1880,0);w(c,0x1881,0x40);w(c,0x1882,0x19);
    w(c,0x1883,0x7f);w(c,0x1884,0);w(c,0x1885,0);w(c,0x1886,0);
    w(c,0x1900,0xd2);
    return c;
}
static void testMode(unsigned writeMode,unsigned readMode,std::array<unsigned,8> expected){
    auto*c=fixture();
    w(c,0x1881,writeMode?0xc0:0x40);
    w(c,0x3c,0x40|readMode);
    // Choose a single colored hardware palette register per frame. All
    // other registers are black, so the exact expected register index at
    // every pixel can be asserted without copying the emulator RGB lookup.
    for(unsigned idx=1;idx<32;++idx){
        if((idx&3u)==0u)continue; // non-palette MARIA registers
        for(unsigned reg=1;reg<32;++reg){
            if((reg&3u)==0u)continue;
            w(c,0x20+reg,reg==idx?0x0f:0);
        }
        auto pixels=frame(c);
        const uint32_t black=pixels[319],white=0xffffffffu;
        assert(black==0xff000000u);
        for(unsigned px=0;px<8;++px){
            const uint32_t wanted=expected[px]==idx?white:black;
            if(pixels[px]!=wanted){
                std::fprintf(stderr,"MARIA mode test: write=%u read=%u idx=%u pixel=%u expected reg=%u got %08x wanted %08x\n",writeMode,readMode,idx,px,expected[px],pixels[px],wanted);
                std::abort();
            }
        }
    }
    cipher7800_destroy(c);
}
static void testMixedModes(){
    auto*c=fixture();
    w(c,0x1880,0);w(c,0x1881,0x40);w(c,0x1882,0x19);w(c,0x1883,0x1f);w(c,0x1884,0);
    w(c,0x1885,1);w(c,0x1886,0xc0);w(c,0x1887,0x19);w(c,0x1888,0x1f);w(c,0x1889,12);
    w(c,0x188a,0);w(c,0x188b,0);
    w(c,0x1900,0xff);w(c,0x1901,0xd2);
    w(c,0x23,0x0f);w(c,0x29,0x0f); // P0C3, P2C1
    w(c,0x3c,0x40);
    auto pixels=frame(c);
    assert(pixels[0]==0xffffffffu);
    assert(pixels[24]==0xffffffffu); // write mode 1 at H=12, second word P2C1
    assert(pixels[26]==0xffffffffu);
    // A subsequent standard 4-byte header must retain write mode 1.
    // The first extended header in the new frame must also select mode 1.
    w(c,0x1881,0xc0);
    w(c,0x1885,1);w(c,0x1886,0x1f);w(c,0x1887,0x19);w(c,0x1888,12);
    w(c,0x1889,0);w(c,0x188a,0);
    pixels=frame(c);
    assert(pixels[24]==0xffffffffu && pixels[26]==0xffffffffu);
    cipher7800_destroy(c);
}
static void testTransparency(){
    auto*c=fixture();
    w(c,0x1880,0);w(c,0x1881,0x5f);w(c,0x1882,0x19);w(c,0x1883,0); // palette2 160A
    w(c,0x1884,1);w(c,0x1885,0xc0);w(c,0x1886,0x19);w(c,0x1887,0x7f);w(c,0x1888,0);
    w(c,0x1889,0);w(c,0x188a,0);
    w(c,0x1900,0xff);w(c,0x1901,0); // transparent write-mode-1 gfx, despite P2==0
    w(c,0x29,0x0f);w(c,0x2a,0x0f);w(c,0x2b,0x0f);
    w(c,0x3c,0x40);
    auto pixels=frame(c);
    assert(pixels[0]==0xffffffffu); // transparent overlay preserves earlier pixel
    w(c,0x3c,0x44); // kangaroo: zero graphics now clears previous pixels
    pixels=frame(c);
    assert(pixels[0]==0xff000000u);
    cipher7800_destroy(c);
}
// Independent pixel-level reference from the Atari Software Guide:
// 320D color bits are graphics data then alternating palette P1/P0;
// 320B color pairs are 73,62,51,40. A zero word is transparent.
static void testMode10AllBytes(){
    auto*c=fixture();
    for(unsigned wm=0;wm<2;++wm){
        w(c,0x1881,wm?0xc0:0x40);w(c,0x3c,0x42);
        for(unsigned pal:{0u,1u,2u,3u,4u,5u,6u,7u}){
            w(c,0x1883,(pal<<5)|31u);
            // Unique grayscale colors for each nonzero register in P0/P4.
            for(unsigned q=0;q<2;++q)for(unsigned col=1;col<4;++col)
                w(c,0x20+16*q+col,q*4+col);
            for(unsigned g=0;g<256;++g){
                w(c,0x1900,g);const auto pixels=frame(c);
                for(unsigned px=0;px<(wm?4u:8u);++px){
                    unsigned color=0;
                    if(wm){
                        const unsigned a=7u-px,b=3u-px;
                        const unsigned wordPair=(g>>(px<2?6u:4u))&3u;
                        if(wordPair)color=((g>>a)&1u)*2u+((g>>b)&1u);
                    }else{
                        const unsigned wordPair=(g>>(6u-2u*(px/2)))&3u;
                        if(wordPair)color=((g>>(7u-px))&1u)*2u+((pal>>(1u-(px&1u)))&1u);
                    }
                    const unsigned gray=color?(unsigned(bool(pal&4u))*4u+color)*17u:0u;
                    if(pixels[px]!=(0xff000000u|gray*0x10101u)){std::fprintf(stderr,"wm=%u pal=%u g=%02x px=%u col=%u got=%08x expected=%08x\n",wm,pal,g,px,color,pixels[px],(0xff000000u|gray*0x10101u));std::abort();}
                }
            }
        }
    }
    cipher7800_destroy(c);
}
int main(){
    testMode(0,0,{15,15,13,13,0,0,14,14}); // 160A
    testMode(0,3,{14,14,0,14,0,0,14,0}); // 320A
    testMode(0,2,{3,3,1,3,0,0,3,1}); // 320D
    testMode(1,0,{3,3,9,9,0,0,0,0}); // 160B
    testMode(1,3,{2,2,0,10,0,0,0,0}); // 320C
    testMode(1,2,{2,2,1,2,0,0,0,0}); // 320B
    testMixedModes();testTransparency();testMode10AllBytes();
    std::puts("PASS CP10 MARIA physical Line RAM: six mode tables, transparent overlap, Kangaroo, mixed write headers");
}
