// CP88: a character map byte and the following graphics bytes consume
// separate three-master-clock accesses in the adopted DMA budget model.
// Atari Software Guide App.3 gives 3-clock map/direct reads and 9 clocks
// total for double-wide; MAME independently accounts 3+6. No claim about
// physical internal sub-phases or the exact silicon DMA-kill instant.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
 auto*c=cipher7800_create();assert(c);std::vector<uint8_t> rom(32768,0xea);rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"synthetic DMA fetch boundary"));
 auto w=[&](unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));};
 w(0x2c,0x18);w(0x30,0x40);w(0x1840,1);w(0x1841,0x18);w(0x1842,0x80);
 for(unsigned z=1;z<=17;++z){w(0x1840+3*z,15);w(0x1841+3*z,0x18);w(0x1842+3*z,0xd0);}
 w(0x18d0,0);w(0x18d1,0);w(0x1950,0);w(0x34,0x1c);w(0x1d00,0xff);w(0x1d01,0xff);w(0x27,0x0f);
 unsigned checks=0,failures=0;
 for(unsigned wide:{1u,2u})for(unsigned residual=0;residual<=12;++residual){
  // Four direct objects, varying the number of extended headers and widths,
  // place the target's first map fetch at each possible remaining budget.
  unsigned ext=5,total=0;for(unsigned e=0;e<=4;++e){unsigned base=16+32+2*e+10+residual;if(base<=426&&(426-base)%3==0){unsigned n=(426-base)/3;if(n>=4&&n<=124){ext=e;total=n;break;}}}assert(ext<=4);
  unsigned p=0x1880,left=total;
  for(unsigned j=0;j<4;++j){unsigned width=std::min(31u,left-(3-j));left-=width;
   w(p++,0);if(j<ext){w(p++,0x40);w(p++,0x80);w(p++,32-width);w(p++,32);}else{w(p++,32-width);w(p++,0x80);w(p++,32);}
  }
  w(p++,0x50);w(p++,0x60);w(p++,0x19);w(p++,0x3f);w(p++,0);w(p++,0);w(p++,0);
  w(0x3c,wide==2?0x50:0x40);cipher7800_step_frame(c);
  Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;assert(cipher7800_maria_line_trace(c,0,&t));
  Cipher7800MariaLineDetail d{};d.struct_size=sizeof d;assert(cipher7800_maria_line_detail(c,0,&d));
  std::vector<uint32_t> pixels(320*240);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
  const unsigned maps=residual>=3?1:0,bytes=residual>=6?std::min(wide,(residual-3)/3):0;
  bool ok=t.character_map_reads==maps&&t.character_graphics_reads==bytes&&t.dma_clocks<=426;
  for(unsigned x=0;x<16;++x)ok &= pixels[x]==(x<bytes*8?0xffffffffu:0xff000000u);
  if(!ok){std::printf("FAIL width=%u remaining=%u map=%u/%u graphics=%u/%u clocks=%u stop=%u firstPixel=%08x\n",wide,residual,t.character_map_reads,maps,t.character_graphics_reads,bytes,t.dma_clocks,d.stop_reason,pixels[0]);++failures;}
  ++checks;
 }
 cipher7800_destroy(c);if(failures){std::printf("FAIL %u/%u DMA boundary cases\n",failures,checks);return 1;}
 std::printf("PASS CP88 MARIA DMA: %u single/double-wide residual-budget cases, map counts, graphics counts and pixels\n",checks);return 0;
}
