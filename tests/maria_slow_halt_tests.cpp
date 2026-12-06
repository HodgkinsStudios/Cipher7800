// CP82: an already-started slow I/O access completes before MARIA owns the
// shared bus. A not-yet-started fast access is still deferred (CP36 fixture).
#include "core/Emulator.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 for(bool pal:{false,true}){
  Emulator e;std::string err;std::vector<uint8_t> rom(32768,0xea);
  std::vector<uint8_t> code={0xad,0x80,0x02,0xa9,0xaa}; // first slow access: one base slot
  for(unsigned i=0;i<16;++i){code.push_back(0x85);code.push_back(0x24);} // 16 WSYNCs
  // At raster 16: BIT zp = three slots, STA abs = three fetch slots,
  // the second slow access starts at slot 7 and finishes at slot 8.
  code.insert(code.end(),{0x24,0x40,0x8d,0x80,0x02});
  auto loop=uint16_t(0x8000+code.size());code.insert(code.end(),{0x4c,uint8_t(loop),uint8_t(loop>>8)});
  std::copy(code.begin(),code.end(),rom.begin());rom[0x7ffc]=0;rom[0x7ffd]=0x80;
  e.setRegionPolicy(pal?2:1);assert(e.loadRomMemory(rom.data(),rom.size(),"synthetic HALT boundary",err));
  auto& b=e.bus(); b.write(0x281,0xff);b.write(0x280,0x55);
  b.write(0x2c,0x18);b.write(0x30,0x40);b.write(0x3c,0x40);
  b.write(0x1840,0);b.write(0x1841,0x18);b.write(0x1842,0x80);
  // one-byte DMA direct object reads RIOT port. Its result changes from
  // color 1 to color 2 precisely when the second slow CPU access commits.
  b.write(0x1880,0x80);b.write(0x1881,0x1f);b.write(0x1882,0x02);b.write(0x1883,0);
  b.write(0x1884,0);b.write(0x1885,0);b.write(0x21,0x0f);b.write(0x22,0x04);
  // Additional zone entries let PAL view the same list on the visible rows.
  for(unsigned z=1;z<16;++z){b.write(0x1840+3*z,15);b.write(0x1841+3*z,0x18);b.write(0x1842+3*z,0x90);}
  b.write(0x1890,0);b.write(0x1891,0);
  e.stepFrame();assert(!e.cpu().halted&&b.read(0x280)==0xaa);
  if(!pal){std::printf("raster 17 pixel=%08x\n",e.framebuffer()[0]);assert(e.framebuffer()[0]==0xff444444u);}
  const auto& f=e.frameTiming();assert(f.cpuAvailableSlots+f.mariaStolenSlots==uint64_t(f.rasters)*113u+(f.rasters+1u)/2u);
 }
 puts("PASS CP82 HALT: started slow write completes before DMA; raster budget remains conserved");
}
