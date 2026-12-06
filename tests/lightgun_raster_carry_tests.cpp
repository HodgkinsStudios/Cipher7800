// CP92: a light-sensor pulse must not be truncated at horizontal blank.
// Use the existing optical approximation's pulse width, not a claim that
// that width is a measured XG-1 analog response. Both ports, both regions.
#include "core/Emulator.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 for(unsigned region:{1u,2u})for(unsigned port:{0u,1u}){
  Emulator e;std::string err;e.setRegionPolicy(region);e.setBiosEnabled(false);
  std::vector<uint8_t> rom(32768,0xea);
  // Synchronize to every raster, sample sensor immediately after WSYNC.
  // Count hits only at the left edge; the light source is at the right edge.
  const uint8_t program[]={0xa9,0,0x85,0x24,0x24,uint8_t(0x0c+port),0x30,2,0xe6,0x40,0x4c,2,0x80};
  for(unsigned i=0;i<sizeof program;++i)rom[i]=program[i];
  rom[0x7ffc]=0;rom[0x7ffd]=0x80;
  assert(e.loadRomMemory(rom.data(),rom.size(),"raster sensor",err));
  auto& b=e.bus();auto run=[&](int x,int y,uint8_t col){e.reset();e.setLightGun(port,true,x,y,false);b.write(0x20,col);b.write(0x3c,0x80);e.stepFrame();return b.read(0x40);};
  unsigned right=run(319,40,0x0f);printf("region %u port %u right-edge hits %u\n",region,port,right);fflush(stdout);assert(right==5);
  assert(run(160,40,0x0f)==0);assert(run(319,40,0)==0);assert(run(-1,-1,0x0f)==0);
  assert(run(319,0,0x0f)==3);assert(run(319,239,0x0f)==3);
 }
 puts("PASS CP92: right-edge sensor carry through horizontal blank; two ports, two regions, dark/offscreen and vertical aperture limits");
}
