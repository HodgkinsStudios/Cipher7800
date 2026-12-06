// CP09: saturated display list does not issue partial over-budget graphic fetches.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core*c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> r(0x8000,0xea);r[0]=0x4c;r[1]=0;r[2]=0x80;
 r[0x7ffc]=0;r[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,r.data(),r.size(),"MARIA hard budget"));
 w(c,0x2c,0x18);w(c,0x30,0x40);
 for(unsigned zone=0;zone<16;zone++){
   w(c,0x1840+3*zone,0x0f);w(c,0x1841+3*zone,0x19);w(c,0x1842+3*zone,0);
 }
 for(unsigned i=0;i<5;i++){
  unsigned p=0x1900+i*4;
  w(c,p,0);w(c,p+1,1);w(c,p+2,0x1a);w(c,p+3,0);
 }
 w(c,0x1914,0);w(c,0x1915,0);
 for(unsigned i=0;i<32;i++)w(c,0x1a00+i,0xff);
 w(c,0x3c,0x40);cipher7800_step_frame(c);
 unsigned saturated=0;
 for(unsigned row=0;row<240;row++){
   Cipher7800MariaLineTrace t{};t.struct_size=sizeof(t);
   Cipher7800MariaLineDetail d{};d.struct_size=sizeof(d);
   assert(cipher7800_maria_line_trace(c,row,&t));
   assert(cipher7800_maria_line_detail(c,row,&d));
   assert(t.dma_clocks<=426u);
   if(t.dma_clocks==426u){assert(d.stop_reason==2);++saturated;}
 }
 assert(saturated>=200);
 cipher7800_destroy(c);
 std::puts("PASS CP09 MARIA: never cross the 426-clock DMA budget, even for saturated line lists");
}
