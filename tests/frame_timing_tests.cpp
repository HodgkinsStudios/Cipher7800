// CP08 trace ABI: DMA+CPU slots, reset/WSYNC accounting, null/size safety.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
    std::vector<uint8_t> rom(32768,0xea);
    rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
    auto*c=cipher7800_create();assert(c);
    assert(cipher7800_api_version()>=0x00010006u);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"frame timing"));
    Cipher7800FrameTiming info{};info.struct_size=sizeof info;
    assert(!cipher7800_frame_timing(nullptr,&info));
    assert(!cipher7800_frame_timing(c,nullptr));
    info.struct_size=sizeof info-1;
    assert(!cipher7800_frame_timing(c,&info));
    info.struct_size=sizeof info;
    assert(cipher7800_frame_timing(c,&info));
    assert(info.frame_number==0&&info.cpu_steps==0);
    cipher7800_step_frame(c);
    assert(cipher7800_frame_timing(c,&info));
    assert(info.frame_number==1&&info.rasters==263);
    assert(info.cpu_steps>3000 && info.cpu_cycles>=29000);
    assert(info.cpu_available_slots+info.maria_stolen_slots==29851u);
    assert(info.maria_stolen_slots==0);
    assert(info.dli_requests==0&&info.riot_irq_entries==0&&info.wsync_stalls==0);
    cipher7800_debug_write(c,0x3c,0x40);
    cipher7800_debug_write(c,0x2c,0x18);
    cipher7800_debug_write(c,0x30,0x40);
    cipher7800_debug_write(c,0x1840,0x0f);
    cipher7800_debug_write(c,0x1841,0x18);
    cipher7800_debug_write(c,0x1842,0x60);
    cipher7800_debug_write(c,0x1860,0);
    cipher7800_debug_write(c,0x1861,0);
    cipher7800_step_frame(c);
    assert(cipher7800_frame_timing(c,&info));
    assert(info.frame_number==2 && info.maria_stolen_slots>0);
    assert(info.cpu_available_slots+info.maria_stolen_slots==29850u);
    // Two NTSC frames cover exactly 263*227 whole SALLY clocks.
    assert(29851u+info.cpu_available_slots+info.maria_stolen_slots==263u*227u);
    cipher7800_reset(c);
    assert(cipher7800_frame_timing(c,&info));
    assert(info.frame_number==0 && info.cpu_cycles==0 && info.rasters==0);
    // Verify the same phase continuity in PAL.
    std::vector<uint8_t> pal(128+rom.size(),0);
    pal[0]=3; const char magic[]="ATARI7800";
    for(unsigned i=0;i<9;++i)pal[i+1]=magic[i];
    pal[51]=0x80;pal[57]=1;
    for(unsigned i=0;i<rom.size();++i)pal[128+i]=rom[i];
    assert(cipher7800_load_rom_bytes(c,pal.data(),pal.size(),"PAL frame phase"));
    cipher7800_step_frame(c);assert(cipher7800_frame_timing(c,&info));
    assert(info.rasters==313 && info.cpu_available_slots+info.maria_stolen_slots==35526u);
    cipher7800_step_frame(c);assert(cipher7800_frame_timing(c,&info));
    assert(info.rasters==313 && 35526u+info.cpu_available_slots+info.maria_stolen_slots==313u*227u);
    cipher7800_destroy(c);
    puts("PASS CP08 frame-timing ABI: per-frame CPU/DMA partition, resets, null and short-output handling");
}
