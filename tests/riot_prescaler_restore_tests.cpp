// CP09 hardware regression for divide-by-1 underrun followed by INTIM acknowledge.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void steps(Cipher7800Core* c,unsigned n){for(unsigned i=0;i<n;i++)assert(cipher7800_step_instruction(c)==2);}
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(0x4000,0xea);
 rom[0x3ffc]=0x00;rom[0x3ffd]=0xc0;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"riot-cp09"));
 // /8 count starts at zero and goes to FF on the first clock.
 cipher7800_debug_write(c,0x0295,0);
 steps(c,1);
 assert(cipher7800_debug_read(c,0x0285)&0x80);
 // In post-underflow /1 mode, the second clock decreases FF to FE.
 assert(cipher7800_debug_read(c,0x0284)==0xfeu);
 assert(!(cipher7800_debug_read(c,0x0285)&0x80));
 // The acknowledgement must restore /8, not leave timer at /1.
 steps(c,3);
 assert(cipher7800_debug_read(c,0x0284)==0xfeu);
 steps(c,1);
 assert(cipher7800_debug_read(c,0x0284)==0xfdu);
 // Program /64, underflow then acknowledge: use the same prescaler.
 cipher7800_debug_write(c,0x0296,0);
 steps(c,1);
 assert(cipher7800_debug_read(c,0x0285)&0x80);
 assert(cipher7800_debug_read(c,0x0284)==0xfeu);
 steps(c,31);assert(cipher7800_debug_read(c,0x0284)==0xfeu);
 steps(c,1);assert(cipher7800_debug_read(c,0x0284)==0xfdu);
 cipher7800_destroy(c);
 // Rockwell R6532 datasheet (1987), p.2-57: 52 loaded at /8
 // triggers at 52*8+1=417 clocks, not at 424 clocks.
 c=cipher7800_create();assert(c);rom[0]=0x4c;rom[1]=0;rom[2]=0xc0;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"R6532 datasheet waveform"));
 cipher7800_debug_write(c,0x0295,52);
 assert(cipher7800_debug_read(c,0x0284)==52);
 assert(cipher7800_step_instruction(c)==3);assert(cipher7800_debug_read(c,0x0284)==51);
 for(unsigned i=1;i<138;++i)assert(cipher7800_step_instruction(c)==3); // t=414
 assert(cipher7800_debug_read(c,0x0284)==0);
 assert(!(cipher7800_debug_read(c,0x0285)&0x80));
 assert(cipher7800_step_instruction(c)==3); // t=417
 assert(cipher7800_debug_read(c,0x0284)==0xff);
 assert(cipher7800_debug_read(c,0x0285)&0x80); // same clock acknowledge protected
 assert(cipher7800_step_instruction(c)==3);
 assert(cipher7800_debug_read(c,0x0284)==0xfc);
 assert(!(cipher7800_debug_read(c,0x0285)&0x80));
 cipher7800_destroy(c);
 std::puts("PASS CP09 RIOT: timer /8 and /64 prescaler resume after INTIM underflow acknowledgement");
}
