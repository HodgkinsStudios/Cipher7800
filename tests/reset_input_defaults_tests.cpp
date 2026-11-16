// CP15: Unpressed fire polarity must be correct on power-up and reset,
// even in a headless ROM runner that never calls the input API.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto* c=cipher7800_create();assert(c);
 auto verify=[&](){
  assert((cipher7800_debug_read(c,0x0c)&0x80)!=0);
  assert((cipher7800_debug_read(c,0x0d)&0x80)!=0);
  for(unsigned a=8;a<12;a++)assert((cipher7800_debug_read(c,uint16_t(a))&0x80)==0);
  assert(cipher7800_debug_read(c,0x280)==0xff);
  assert((cipher7800_debug_read(c,0x282)&0x0b)==0x0b);
 };
 verify();
 cipher7800_set_inputs(c,uint16_t((1<<4)|(1<<10)|(1<<14)));
 assert((cipher7800_debug_read(c,0x0c)&0x80)==0);
 assert((cipher7800_debug_read(c,0x0d)&0x80)==0);
 cipher7800_reset(c);verify();
 std::vector<uint8_t> rom(32768,0xea);rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP15-InputReset"));verify();
 cipher7800_destroy(c);
 puts("PASS CP15: released fire/joystick/switch inputs after power-on, reset and ROM load");
}
