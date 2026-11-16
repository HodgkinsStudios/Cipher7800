// CP08: DMA saturation must not guarantee phantom CPU progress.
// Synthetic ROM and RAM data, no externally copyrighted test binaries.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core*c,unsigned addr,unsigned data){cipher7800_debug_write(c,uint16_t(addr),uint8_t(data));}
static Cipher7800Core* core(){
    std::vector<uint8_t> rom(0x8000,0xea);
    rom[0]=0x4c;rom[1]=0;rom[2]=0x80;
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"MARIA bus ownership"));return c;
}
static uint64_t ticks(Cipher7800Core*c){Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));return s.cycles;}
int main(){
    auto* plain=core();const uint64_t initial=ticks(plain);cipher7800_step_frame(plain);
    const uint64_t plainCpu=ticks(plain)-initial;
    auto* full=core();
    w(full,0x2c,0x18);w(full,0x30,0x40);
    for(unsigned zone=0;zone<16;zone++){
        w(full,0x1840+zone*3,0x0f);w(full,0x1841+zone*3,0x19);w(full,0x1842+zone*3,0x00);
    }
    // Five 31-byte sprites yield >440 MARIA DMA clocks on each raster.
    for(unsigned i=0;i<5;i++){
        const unsigned p=0x1900+i*4;
        w(full,p,0x00);w(full,p+1,1);w(full,p+2,0x1a);w(full,p+3,0);
    }
    w(full,0x1914,0);w(full,0x1915,0);
    for(unsigned i=0;i<32;i++)w(full,0x1a00+i,0xff);
    w(full,0x3c,0x40);
    cipher7800_step_frame(full);
    const uint64_t heavyCpu=ticks(full)-7;
    Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;
    assert(cipher7800_maria_line_trace(full,0,&t));
    assert(t.dma_enabled && t.dma_clocks>=440);
    assert(plainCpu>29000);
    assert(heavyCpu<6000); // seven genuinely free head-start cycles per DMA scanline
    assert(heavyCpu<plainCpu/5);
    printf("PASS CP08 MARIA full DMA: plain CPU=%llu, bus-saturated CPU=%llu, first line DMA=%u clocks\n",
       (unsigned long long)plainCpu,(unsigned long long)heavyCpu,t.dma_clocks);
    cipher7800_destroy(full);cipher7800_destroy(plain);
}
