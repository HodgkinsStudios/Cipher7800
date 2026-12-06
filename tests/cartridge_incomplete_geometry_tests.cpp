// CP110: do not turn an incomplete bank dump into a false compatibility pass.
#include "core/Emulator.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
static std::vector<uint8_t> image(unsigned version,unsigned legacy,unsigned mapper,unsigned opt,unsigned declared,unsigned actual){
    std::vector<uint8_t> v(128+actual,0);
    v[0]=version; std::copy_n("ATARI7800",9,v.begin()+1);
    for(unsigned i=0;i<4;++i)v[49+i]=uint8_t(declared>>(24-8*i));
    v[53]=uint8_t(legacy>>8); v[54]=uint8_t(legacy);v[55]=v[56]=1;
    v[64]=uint8_t(mapper);v[65]=uint8_t(opt);
    for(unsigned i=0;i<actual;++i)v[128+i]=uint8_t((i>>14)+1);
    return v;
}
int main(){
    unsigned checks=0;std::string err;
    // Original nine-bank geometry and incomplete eight-bank capture;
    // ordinary eight-bank geometry and invalid three-bank capture;
    // single-bank SG+RAM is not a supported standard SG board.
    for(unsigned ver:{1u,3u,4u}) for(unsigned policy:{0u,1u,2u}){
        struct Case{unsigned type,option,declared,actual;bool supported;};
        for(auto c:{Case{10,4,0x24000,0x24000,true},Case{10,4,0x24000,0x20000,false},
                    Case{2,0,0x20000,0x20000,true},Case{2,0,0x20000,0xc000,false},
                    Case{6,1,0x4000,0x4000,false},Case{6,1,0x8000,0x8000,true}}){
            Emulator e;e.setBiosEnabled(false);e.setBank6Policy(policy);
            auto v=image(ver,c.type,1,c.option,c.declared,c.actual);
            assert(e.loadRomMemory(v.data(),v.size(),"synthetic geometry",err));
            assert(e.cartridge().supportedMapper()==c.supported);++checks;
            assert(e.running()==c.supported);++checks;
            assert(e.cartridge().bytes().size()==c.actual);++checks;
            assert(std::equal(e.cartridge().bytes().begin(),e.cartridge().bytes().end(),v.begin()+128));++checks;
            if(!c.supported){
                auto& cart=e.cartridge();for(unsigned a:{0x4000u,0x8000u,0xc000u,0xffffu}){
                    assert(cart.read(a)==0xff&&cart.read(a,true)==0xff);++checks;
                }
                e.stepFrame();assert(e.timing().frames==0);++checks;
            }
        }
    }
    std::printf("PASS CP110 incomplete cartridge geometry: %u checks across header versions and mapping policies\n",checks);
}
