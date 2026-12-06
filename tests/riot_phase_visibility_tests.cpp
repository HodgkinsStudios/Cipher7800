// CP15: during one scanline RIOT must advance before post-HBLANK SALLY
// instructions. The CP14 end-of-raster-only ticker exposed stale INSTAT.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 // 4 NOPs use the first eight cycles, then poll INSTAT and store the flag.
 // Spin forever without overwriting the capture byte.
 const uint8_t code[]={0xea,0xea,0xea,0xea,0xad,0x85,0x02,0x85,0x40,0x4c,0x09,0x80};
 for(unsigned i=0;i<sizeof code;++i)rom[i]=code[i];
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP15 RIOT phase"));
 cipher7800_debug_write(c,0x0294,0); // Underflow after first RIOT clock.
 cipher7800_step_frame(c);
 const auto flags=cipher7800_debug_read(c,0x0040);
 std::printf("CP15 sampled RIOT INSTAT in CPU tail: %02X\n",flags);
 assert((flags&0x80u)!=0u);
 // System timer total must still reflect full physical frame (no duplicate ticks).
 assert((cipher7800_debug_read(c,0x0285)&0x80u)!=0u);
 cipher7800_destroy(c);
 // CP26: use CPU instructions, not debugger writes, to prove the timer
 // write occurs on the final bus access and a subsequent read sees elapsed clocks.
 c=cipher7800_create();assert(c);
 const uint8_t accesses[]={0xa9,0x20,0x8d,0x94,0x02,0xad,0x84,0x02};
 for(unsigned i=0;i<sizeof accesses;++i)rom[i]=accesses[i];
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP26 timed RIOT bus"));
 assert(cipher7800_step_instruction(c)==2);
 assert(cipher7800_step_instruction(c)==4);
 assert(cipher7800_debug_read(c,0x0284)==0x20); // no pre-write clocks charged to new timer
 assert(cipher7800_step_instruction(c)==5); // 4 bus cycles + accumulated slow half-cycle
 Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));
 assert(s.a==0x1b); // timer sampled after five clocks, not before the instruction
 cipher7800_destroy(c);
 std::puts("PASS CP15 RIOT IRQ flags visible after pre-DMA phase, no end-raster-only delay");
}
