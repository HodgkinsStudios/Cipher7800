#include "cipher7800/core_api.h"
#include <cassert>
#include <vector>
#include <cstdio>
int main(){
 auto*c=cipher7800_create();std::vector<uint8_t> rom(0x8000,0xea);
 rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"riot-fixture"));
 cipher7800_set_inputs(c,uint16_t(1u<<0));
 assert((cipher7800_debug_read(c,0x280)&0x10)==0); // P1 up active low
 cipher7800_debug_write(c,0x281,0x10); // bit 4 output
 cipher7800_debug_write(c,0x280,0xff); // output latch
 assert((cipher7800_debug_read(c,0x280)&0x10)==0); // PA pin remains grounded
 cipher7800_set_inputs(c,0);
 assert((cipher7800_debug_read(c,0x280)&0x10)!=0); // release exposes high latch
 cipher7800_set_inputs(c,uint16_t(1u<<0));
 cipher7800_debug_write(c,0x281,0);
 assert((cipher7800_debug_read(c,0x280)&0x10)==0);
 cipher7800_set_inputs(c,0);
 assert(cipher7800_debug_read(c,0x280)==0xff);
 // Register aliases ignore A3/A4 and must address the same port state.
 for(unsigned offset: {0u,8u,16u,24u}){
   cipher7800_debug_write(c,0x281+offset,0xff);
   cipher7800_debug_write(c,0x280+offset,0x5a);
   assert(cipher7800_debug_read(c,0x281)==0xff);
   assert(cipher7800_debug_read(c,0x280)==0x5a);
   assert(cipher7800_debug_read(c,0x280+offset)==0x5a);
   cipher7800_debug_write(c,0x283+offset,0xff);
   cipher7800_debug_write(c,0x282+offset,0xa5);
   assert(cipher7800_debug_read(c,0x283)==0xff);
   assert(cipher7800_debug_read(c,0x282+offset)==0xa5);
 }
 cipher7800_debug_write(c,0x294,2); // TIM1T 1-cycle timer, underflows after 3 ticks
 assert(cipher7800_debug_read(c,0x284)==2);
 assert(cipher7800_step_instruction(c)==3); // JMP
 assert((cipher7800_debug_read(c,0x285)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x285)&0x80)!=0);
 assert(cipher7800_debug_read(c,0x284)==0xff); // same-cycle read preserves flag
 assert((cipher7800_debug_read(c,0x285)&0x80)!=0);
 assert(cipher7800_step_instruction(c)==3);
 assert(cipher7800_debug_read(c,0x284)==0xfc); // later read acknowledges flag
 assert((cipher7800_debug_read(c,0x285)&0x80)==0);
 cipher7800_debug_write(c,0x295,9); // TIM8T
 assert(cipher7800_debug_read(c,0x284)==9);
 assert((cipher7800_debug_read(c,0x285)&0x80)==0);
 cipher7800_reset(c);
 cipher7800_debug_write(c,0x281,0xff);cipher7800_debug_write(c,0x283,0xff);
 assert(cipher7800_debug_read(c,0x280)==0 && cipher7800_debug_read(c,0x282)==0);
 cipher7800_destroy(c);
 puts("PASS RIOT: input direction, DDR/output latch, 1/8-clock timers and underflow flag");
}
