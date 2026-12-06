// RIOT timer runs on system phi2, not just when CPU executes instructions.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);rom[0]=0x4c;rom[1]=0;rom[2]=0x80;
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"riot-clock"));
 // Program a long divider; over one ~29,850-cycle NTSC raster sweep the
 // timer should decrement by about 29 regardless of MARIA DMA/CPU WSYNC.
 cipher7800_debug_write(c,0x297,255);
 cipher7800_step_frame(c);
 unsigned v=cipher7800_debug_read(c,0x284);
 assert(v>=220 && v<=235);
 cipher7800_debug_write(c,0x294,0);
 assert(cipher7800_step_instruction(c)==3);
 assert((cipher7800_debug_read(c,0x285)&0x80)!=0);
 assert(cipher7800_debug_read(c,0x284)==0xfe); // 29851 mod 3 = 1: only two remaining JMP cycles elapse
 assert((cipher7800_debug_read(c,0x285)&0x80)==0);
 cipher7800_destroy(c);
 std::printf("PASS RIOT phi2 timing and interrupt acknowledge (timer after frame=%u)\n",v);
}
