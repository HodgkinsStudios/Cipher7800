// CP102: each display-list header byte consumes two MARIA clocks in the
// existing aggregate budget model (Atari Software Guide, Appendix 3).
// An incomplete object must not commit its header or write mode, but every
// complete byte fetch still drives the shared bus. No silicon-phase claim.
#include "core/MemoryBus.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 unsigned cases=0,fail=0,modeCases=0,modeFail=0;
 for(bool pal:{false,true})for(unsigned delay:{0u,4u})for(bool extended:{false,true})
 for(unsigned residual=0;residual<(extended?10u:8u);++residual){
  std::array<uint8_t,4096> ram{};Tia tia;Maria maria;Riot6532 riot;BiosStore bios;Cartridge cart;
  MemoryBus b(ram,tia,maria,riot,bios,cart);std::vector<uint8_t> rom(32768,0x55);std::string err;
  assert(cart.loadMemory(rom.data(),rom.size(),"synthetic header boundary",err));maria.reset();maria.pal=pal;
  b.write(0x2c,0x18);b.write(0x30,0x40);b.write(0x3c,0x40);
  b.write(0x1840,1);b.write(0x1841,0x18);b.write(0x1842,0x80);
  // Four complete objects use precisely the budget before the target header.
  const unsigned limit=426-delay;unsigned ext=5,total=0;
  for(unsigned e=0;e<=4;++e){unsigned base=16+32+2*e+residual;if(base<=limit&&(limit-base)%3==0){unsigned n=(limit-base)/3;if(n>=4&&n<=124){ext=e;total=n;break;}}}
  assert(ext<=4);unsigned ptr=0x1880,left=total;
  for(unsigned j=0;j<4;++j){unsigned width=std::min(31u,left-(3-j));left-=width;
   b.write(ptr++,0);if(j<ext){b.write(ptr++,0x40);b.write(ptr++,0x80);b.write(ptr++,0x20|(32-width));b.write(ptr++,160);}else{b.write(ptr++,0x20|(32-width));b.write(ptr++,0x80);b.write(ptr++,160);}}
  const uint8_t bytes[]={0x12,uint8_t(extended?0xc0:0x3f),0x91,uint8_t(extended?0x3f:0x45),0x45};
  for(unsigned i=0;i<(extended?5u:4u);++i)b.write(ptr+i,bytes[i]);
  maria.beginRaster(15);assert(maria.prepareRaster(b,15)==2);maria.beginRaster(16);
  maria.prepareRaster(b,16,delay);
  // The write-only MARIA register returns the current open bus value.
  const uint8_t observed=b.cpuRead(0x20),expected=residual>=2?bytes[residual/2-1]:0x55;
  // Test the bus rather than host crop: PAL raster 17 is outside the viewport.
  if(observed!=expected){std::printf("FAIL %s delay=%u extended=%d residual=%u bus=%02x expected=%02x\n",pal?"PAL":"NTSC",delay,extended,residual,observed,expected);++fail;}
  if(!pal){auto t=maria.scanlineTrace[0];if(!(t.headers==4&&t.directBytes==total&&t.dmaClocks==limit&&t.stopReason==2)){printf("TRACE residual=%u headers=%u direct=%u expected=%u clocks=%u stop=%u\n",residual,t.headers,t.directBytes,total,t.dmaClocks,t.stopReason);++fail;}}
  if(!pal){
   // The partial extended header has WM=1. The following raster's
   // ordinary header must still render in the previous WM=0 (8 pixels).
   b.write(0x1880,0);b.write(0x1881,0x3f);b.write(0x1882,0x80);b.write(0x1883,0);
   b.write(0x1884,0);b.write(0x1885,0);b.write(0x25,0x0f);
   maria.beginRaster(17);maria.prepareRaster(b,17);maria.beginRaster(18);maria.displayUntil(18,454,true);
   bool ok=true;for(unsigned x=0;x<12;++x)ok&=maria.framebuffer[320+x]==(x<8?0xffffffffu:0xff000000u);
   if(!ok){printf("FAIL incomplete header committed write mode, extended=%d residual=%u\n",extended,residual);++modeFail;}++modeCases;
  }
  ++cases;
 }
 std::printf("%u/%u complete-header-byte boundary checks passed\n",cases-fail,cases);std::printf("%u/%u following-raster write-mode checks passed\n",modeCases-modeFail,modeCases);return (fail||modeFail)?1:0;
}
