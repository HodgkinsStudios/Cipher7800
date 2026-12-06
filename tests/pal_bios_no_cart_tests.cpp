#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <unistd.h>
namespace fs=std::filesystem;
static unsigned pc(Cipher7800Core* c){Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));return s.pc;}
static std::vector<uint8_t> fixture(size_t n){
 std::vector<uint8_t>b(n,0xea);const unsigned base=n==16384?0xc000:0xf000; const unsigned start=0xf100,off=start-base;
 // Enable MARIA and select BIOS, copy a presence probe to RAM, then
 // jump there. The code turns off BIOS and checks the undriven socket.
 const uint8_t boot[]={0xa9,0x02,0x85,0x01,0xa2,0x00,0xbd,0x20,uint8_t(start>>8),0x9d,0x00,0x18,0xe8,0xe0,0x15,0xd0,0xf5,0x4c,0x00,0x18};
 const uint8_t probe[]={0xa9,0x06,0x85,0x01,0xa2,0x7f,0xbd,0x00,0xfe,0xc9,0xfe,0xd0,0x07,0xbd,0x80,0xfd,0xc9,0xfd,0xf0,0x01,0x02,0x4c,0x15,0x18};
 std::copy(std::begin(boot),std::end(boot),b.begin()+off);std::copy(std::begin(probe),std::end(probe),b.begin()+off+0x20);
 // Copy the entire RAM probe, including its stable success loop.
 b[off+14]=sizeof(probe);b[n-4]=0;b[n-3]=uint8_t(start>>8);return b;
}
int main(){
 auto pal=fixture(16384),ntsc=fixture(4096);auto*c=cipher7800_create();assert(c);assert(!cipher7800_running(c));assert(cipher7800_step_instruction(c)==0);
 assert(cipher7800_load_bios_bytes(c,ntsc.data(),ntsc.size()));assert(!cipher7800_running(c));assert(cipher7800_video_nominal_fps(c)==60);
 assert(cipher7800_load_bios_bytes(c,pal.data(),pal.size()));assert(!cipher7800_rom_loaded(c));assert(!cipher7800_mapper_supported(c));assert(cipher7800_running(c));assert(cipher7800_video_nominal_fps(c)==50);assert(pc(c)==0xf100);
 // Single-step through firmware presence probe and confirm no cartridge
 // is falsely reported, and empty external bus reads do not drive $FF.
 for(unsigned j=0;j<300&&pc(c)!=0x1815;++j){assert(cipher7800_step_instruction(c)>0);Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s)&&!s.halted);}
 assert(pc(c)==0x1815);assert(!cipher7800_rom_loaded(c));
 cipher7800_reset(c);cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);
 cipher7800_pause(c,1);assert(!cipher7800_running(c));cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);cipher7800_pause(c,0);assert(cipher7800_running(c));
 cipher7800_set_bios_enabled(c,0);assert(!cipher7800_running(c));assert(cipher7800_step_instruction(c)==0);cipher7800_set_bios_enabled(c,1);assert(cipher7800_running(c));
 cipher7800_set_region_policy(c,1);assert(!cipher7800_running(c));cipher7800_set_region_policy(c,2);assert(cipher7800_running(c));
 // A real cartridge replaces the no-cart source, even if not supported.
 std::vector<uint8_t> cart(32768,0xea);cart[32764]=0;cart[32765]=0x90;assert(cipher7800_load_rom_bytes(c,cart.data(),cart.size(),"fixture.bin"));assert(cipher7800_rom_loaded(c)&&cipher7800_mapper_supported(c));cipher7800_set_bios_enabled(c,0);assert(pc(c)==0x9000);
 cipher7800_destroy(c);std::cout<<"PASS PAL firmware-only boot, empty socket bus, pause, bypass, forced timing and cartridge replacement\n";
}
