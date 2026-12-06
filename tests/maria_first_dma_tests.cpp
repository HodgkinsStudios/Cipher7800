// CP82: the measured per-frame startup cost is paid once, not tied to a
// hardcoded raster. Late activation is a model choice for undocumented use.
#include "core/MemoryBus.hpp"
#include <cassert>
#include <cstdio>
using namespace cipher7800;
int main(){
    std::array<uint8_t,4096> ram{}; Tia tia; Maria maria; Riot6532 riot;
    BiosStore bios; Cartridge cart; MemoryBus bus(ram,tia,maria,riot,bios,cart);
    auto setup=[&](unsigned offset){
        maria.reset();bus.reset();bus.write(0x2c,0x18);bus.write(0x30,0x40);
        for(unsigned i=0;i<16;++i){bus.write(0x1840+i*3,uint8_t(offset));bus.write(0x1841+i*3,0x18);bus.write(0x1842+i*3,0x80);}
        bus.write(0x1880,0);bus.write(0x1881,0); // empty display list
    };
    for(bool pal:{false,true})for(unsigned start:{15u,22u,55u})for(unsigned offset:{0u,15u}){
        setup(offset);maria.pal=pal;
        for(unsigned frame=0;frame<2;++frame){
            maria.startFrame();const auto before=maria.dmaMariaCycles;const auto zonesBefore=maria.zoneLoads;
            bus.write(0x3c,0x60);
            for(unsigned line=15;line<start;++line){maria.beginRaster(line);assert(maria.prepareRaster(bus,line)==0);}
            bus.write(0x3c,0x40);maria.beginRaster(start);
            unsigned base=offset?16:24;
            unsigned firstGraphics=start;
            unsigned firstCost=base+8;
            if(start==15u){
                // End-of-blank latch fetches DLL, not an object row.
                assert(maria.prepareRaster(bus,start)==2u);
                assert(maria.dmaMariaCycles-before==8u);
                assert(maria.zoneLoads==zonesBefore+1);
                ++firstGraphics;firstCost=base;
                maria.beginRaster(firstGraphics);
            }
            assert(maria.prepareRaster(bus,firstGraphics)==firstCost/4);
            assert(maria.dmaMariaCycles-before==base+8);
            // Disable and restart DMA without resetting frame; no second fee.
            bus.write(0x3c,0x60);maria.beginRaster(firstGraphics+1);assert(maria.prepareRaster(bus,firstGraphics+1)==0);
            bus.write(0x3c,0x40);maria.beginRaster(firstGraphics+2);assert(maria.prepareRaster(bus,firstGraphics+2)==base/4);
            assert(maria.dmaMariaCycles-before==2*base+8);
        }
    }
    // A late bus grant must reduce saturated DMA's render budget, not
    // merely clip the number of CPU slots after already fetching graphics.
    setup(15);maria.pal=false;bus.write(0x3c,0x40);
    for(unsigned i=0;i<12;++i){unsigned p=0x1880+4*i;bus.write(p,0);bus.write(p+1,1);bus.write(p+2,0x19);bus.write(p+3,0);}
    bus.write(0x18b0,0);bus.write(0x18b1,0);
    for(unsigned delay:{0u,4u}){maria.startFrame();maria.beginRaster(15);assert(maria.prepareRaster(bus,15)==2u);maria.beginRaster(16);const auto before=maria.dmaMariaCycles;
      const auto stolen=maria.prepareRaster(bus,16,delay);
      assert(maria.dmaMariaCycles-before==426u-delay);
      assert(stolen==(426u-delay+3u)/4u);
      assert(maria.scanlineTrace[0].stopReason==2);
    }
    puts("PASS CP82 MARIA: per-frame first-DMA charge, NTSC/PAL, early/late startup, zone-end and continuation, disable/re-enable and frame reset");
}
