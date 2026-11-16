// WSYNC must discard unused per-raster CPU time, never carry it as credit.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
static Cipher7800CpuState cpu(Cipher7800Core* c){Cipher7800CpuState s{};s.struct_size=sizeof s; assert(cipher7800_cpu_state(c,&s));return s;}
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 const uint8_t program[]={0xee,0,0x18,0xad,2,0x18,0xf0,3,0x8d,0x24,0,0x4c,0,0x80};
 for(size_t i=0;i<sizeof program;i++)rom[i]=program[i];
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"wsync-credit"));
 cipher7800_debug_write(c,0x1802,1); // writes WSYNC every iteration
 cipher7800_step_frame(c);
 auto first=cpu(c);assert(!first.halted);
 assert(first.cycles<9000); // should execute at most ~1 loop per raster
 cipher7800_debug_write(c,0x1802,0); // no more WSYNCs
 cipher7800_step_frame(c);
 auto second=cpu(c);assert(!second.halted);
 const uint64_t delta=second.cycles-first.cycles;
 assert(delta>25000 && delta<34000); // <= one frame of CPU budget
 cipher7800_destroy(c);
 std::printf("PASS WSYNC timing: stalled first-frame CPU=%llu; next-frame CPU cycles=%llu (no saved credit)\n",(unsigned long long)first.cycles,(unsigned long long)delta);
}
