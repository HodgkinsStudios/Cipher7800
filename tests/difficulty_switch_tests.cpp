#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
int main(){
 auto*c=cipher7800_create();assert(c);
 assert(cipher7800_difficulty_switches(c)==3);
 for(unsigned mask=0;mask<4;++mask){
  cipher7800_set_difficulty_switches(c,uint8_t(mask|0xfcu));
  assert(cipher7800_difficulty_switches(c)==mask);
  assert((cipher7800_debug_read(c,0x282)&0xc0)==(mask<<6));
  cipher7800_set_inputs(c,uint16_t(1u<<13));
  assert((cipher7800_debug_read(c,0x282)&0xc1)==(mask<<6));
  cipher7800_debug_write(c,0x283,0xc0); // DDR outputs override external switches
  cipher7800_debug_write(c,0x282,0x40);
  assert((cipher7800_debug_read(c,0x282)&0xc0)==0x40);
  cipher7800_reset(c);
  assert((cipher7800_debug_read(c,0x282)&0xc1)==((mask<<6)|1));
 }
 cipher7800_destroy(c);puts("PASS CP42: console difficulty switches, RIOT DDR, momentary controls and reset persistence");
}
