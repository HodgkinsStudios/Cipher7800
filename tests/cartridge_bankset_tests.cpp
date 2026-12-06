#include "cipher7800/core_api.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
static std::vector<uint8_t> cart(unsigned banks,unsigned version,unsigned type,unsigned mapper,unsigned opt){
    std::vector<uint8_t> b(128+banks*0x4000u,0);
    b[0]=version;const char* magic="ATARI7800";std::copy(magic,magic+9,b.begin()+1);
    unsigned len=banks*0x4000u;for(int i=0;i<4;++i)b[49+i]=uint8_t(len>>(24-i*8));
    b[53]=type>>8;b[54]=type;b[55]=b[56]=1;b[64]=mapper;b[65]=opt;
    for(unsigned i=0;i<banks;++i)std::fill(b.begin()+128+i*0x4000u,b.begin()+128+(i+1)*0x4000u,uint8_t(i));
    unsigned cpuBanks=(type&0x2000u || opt&0x80u)?banks/2:banks;
    size_t last=128+(cpuBanks-1)*0x4000u;b[last]=0x4c;b[last+1]=0;b[last+2]=0xc0;
    b[last+0x3ffc]=0;b[last+0x3ffd]=0xc0;return b;
}
static void w(Cipher7800Core*c,unsigned a,unsigned v){cipher7800_debug_write(c,a,v);}
static uint8_t r(Cipher7800Core*c,unsigned a){return cipher7800_debug_read(c,a);}
static void load(Cipher7800Core*c,const std::vector<uint8_t>& b){assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"synthetic board"));assert(cipher7800_mapper_supported(c));}
static void display(Cipher7800Core*c,unsigned address){
    w(c,0x2c,0x18);w(c,0x30,0x40);w(c,0x1840,0);w(c,0x1841,0x18);w(c,0x1842,0x80);
    w(c,0x1880,address&255);w(c,0x1881,0x1f);w(c,0x1882,address>>8);w(c,0x1883,0);
    w(c,0x1884,0);w(c,0x1885,0);w(c,0x21,0x2f);w(c,0x22,0x6f);w(c,0x23,0xbf);w(c,0x3c,0x40);
    cipher7800_step_frame(c);std::vector<uint32_t> pixels(320*240);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]!=pixels[8]); // DMA used nontransparent graphics from MARIA view
    assert(pixels[0]==pixels[6]);
}
int main(){auto*c=cipher7800_create();assert(c);
    // Larger SuperGame carts: all 5 ROM bank select lines wired.
    auto b=cart(32,3,2,0,0);load(c,b);w(c,0x8000,19);assert(r(c,0x8004)==19);w(c,0x8000,31);assert(r(c,0x8004)==31);
    b=cart(17,4,0,1,4);load(c,b);w(c,0x8000,15);assert(r(c,0x8004)==16&&r(c,0x4004)==0);
    // Legacy linear RAM and mirrored EXRAM/A8 (adjacent pages alias).
    b=cart(2,3,4,0,0);load(c,b);w(c,0x4000,0xab);assert(r(c,0x4000)==0xab);
    for(unsigned ver:{3u,4u}){b=cart(2,ver,0x80,0,2);load(c,b);w(c,0x4025,0x35);assert(r(c,0x4125)==0x35);w(c,0x4225,0x78);assert(r(c,0x4325)==0x78&&r(c,0x4025)==0x35);}
    // EXRAM/X2: independent RAM banks, simultaneous ROM latch, both header versions.
    for(unsigned ver:{3u,4u})for(unsigned banks:{8u,16u}){
        b=cart(banks,ver,0x22,1,6);load(c,b);
        w(c,0x4000,0x2a);w(c,0x7fff,0xa2);
        w(c,0x8000,0x13);assert(r(c,0x8004)==3&&r(c,0x4000)==0&&r(c,0x7fff)==0);
        w(c,0x4000,0x55);w(c,0x7fff,0x66);
        w(c,0x8000,0x02);assert(r(c,0x8004)==2&&r(c,0x4000)==0x2a&&r(c,0x7fff)==0xa2);
        w(c,0x8000,0x11);assert(r(c,0x8004)==1&&r(c,0x4000)==0x55&&r(c,0x7fff)==0x66);
        display(c,0x4000); // MARIA sees the selected RAM bank as well
        cipher7800_reset(c);assert(r(c,0x4000)==0&&r(c,0x8004)==0);
    }
    // Unverified X2 board geometry and conflicting legacy options are rejected.
    b=cart(32,4,0,1,6);assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"unknown X2 geometry"));assert(!cipher7800_mapper_supported(c));
    b=cart(8,3,0x26,0,0);assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"conflicting options"));assert(!cipher7800_mapper_supported(c));
    // Two flat 32K banksets: distinct graphics byte in MARIA ROM.
    for(unsigned ver:{3u,4u}){b=cart(4,ver,0x2000,0,0x80);b[128+0x10]=0; /* CPU byte */
        b[128+0x8000+0x10]=0x55;load(c,b);assert(r(c,0x8010)==0);display(c,0x8010);}
    // 2x128K SuperGame bankset: one bank select drives both ROM halves.
    b=cart(16,4,0,1,0x85);b[128+10*0x4000+0x10]=0x55;load(c,b);w(c,0x8000,2);assert(r(c,0x8010)==2&&r(c,0x4004)==6);display(c,0x8010);
    // Extended 2x52K, covers $3000-$FFFF. Both bus owners must see
    // cartridge data at $3000 rather than the normal console RAM mirror.
    for(unsigned ver:{3u,4u}){
        b.assign(128+2*0xd000u,0);b[0]=ver;const char* magic="ATARI7800";
        std::copy(magic,magic+9,b.begin()+1);b[49]=0;b[50]=1;b[51]=0xa0;b[52]=0;
        b[53]=0x20;b[54]=1;b[64]=0;b[65]=0x80;b[67]=5; // POKEY@4000 write-only
        b[128+0x10]=0x12;b[128+0xd000+0x10]=0x55;
        b[128+0x1000]=0x6c;
        b[128+0x9000]=0x4c;b[128+0x9001]=0;b[128+0x9002]=0xc0;
        b[128+0xcffc]=0;b[128+0xcffd]=0xc0;
        load(c,b);assert(r(c,0x3010)==0x12);w(c,0x3010,0x99);assert(r(c,0x3010)==0x12);
        w(c,0x4000,0x20);assert(r(c,0x4000)==0x6c); // writes POKEY, reads ROM
        display(c,0x3010);
    }
    // HALT RAM: Sally reads its own 16K; writes at C000 populate Maria RAM.
    b=cart(4,4,0,0,0x83);load(c,b);w(c,0x4010,0);w(c,0xc010,0x55);assert(r(c,0x4010)==0);assert(r(c,0xc010)==1);display(c,0x4010);
    cipher7800_reset(c);assert(r(c,0x4010)==0);
    cipher7800_destroy(c);puts("PASS CP24: extended SG, linear RAM, mirrored A8, X2 banked RAM, bankset CPU/DMA ROM and HALT RAM");
}
