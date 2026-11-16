#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
int main(){
 auto*c=cipher7800_create();assert(c);
 cipher7800_set_inputs(c,0);
 for(unsigned i=8;i<12;i++)assert((cipher7800_debug_read(c,uint16_t(i))&0x80)==0);
 assert((cipher7800_debug_read(c,0x0c)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x0d)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x282)&0x0b)==0x0b);
 // Enable real two-button wiring via SWCHB output bits 2 and 4.
 cipher7800_debug_write(c,0x283,0x14);
 cipher7800_debug_write(c,0x282,0x00);
 cipher7800_set_inputs(c,uint16_t(1u<<4));
 assert((cipher7800_debug_read(c,0x08)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x09)&0x80)==0);
 assert((cipher7800_debug_read(c,0x0c)&0x80)==0);
 cipher7800_set_inputs(c,uint16_t((1u<<5)|(1u<<10)|(1u<<14)));
 assert((cipher7800_debug_read(c,0x08)&0x80)==0);
 assert((cipher7800_debug_read(c,0x09)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x0a)&0x80)!=0);
 assert((cipher7800_debug_read(c,0x0d)&0x80)==0);
 assert((cipher7800_debug_read(c,0x282)&0x08)==0);
 cipher7800_destroy(c);
 puts("PASS input ports: P0/P1 fire polarity, conventional fire, pause switch bit");
}
