// CP99: original SOUPER 512 KiB memory mapper; no commercial data required.
#include "core/Emulator.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
using namespace cipher7800;
static std::vector<uint8_t> image(unsigned version){
    std::vector<uint8_t> v(128+0x80000);
    v[0]=version;std::copy_n("ATARI7800",9,v.begin()+1);
    v[50]=8;v[53]=0x10;v[55]=v[56]=1;v[64]=4;
    for(unsigned p=0;p<0x80000;++p)v[128+p]=uint8_t((p>>12)^(p>>7)^p);
    v[128+0x7c000]=0x4c;v[128+0x7c001]=0;v[128+0x7c002]=0xc0;
    v[128+0x7fffc]=0;v[128+0x7fffd]=0xc0;
    return v;
}
int main(){
    Emulator e; e.setBiosEnabled(false); e.setExpansionPolicy(0); std::string err;
    unsigned checks=0;
    for(unsigned ver:{3u,4u}){
        auto v=image(ver);assert(e.loadRomMemory(v.data(),v.size(),"SOUPER synthetic",err));
        auto& b=e.bus(); const auto& c=e.cartridge();assert(c.supportedMapper()&&c.souper());
        assert(c.info().warning.find("BupChip")!=std::string::npos);
        auto rom=[&](unsigned p){return v[128+p];};
        for(unsigned bank=0;bank<32;++bank){
            b.write(0x8000,bank|0xe0);assert(c.selectedBank()==bank);
            for(unsigned a:{0x8000u,0x8123u,0x9fffu,0xa000u,0xbfffu}){
                assert(b.read(a)==rom(bank*0x4000+(a&0x3fff)));assert(b.dmaRead(a)==b.read(a));++checks;
            }
            assert(b.read(0xfffc)==0&&b.read(0xfffd)==0xc0);
        }
        // Flat RAM, then all eight physical 4 KiB pages reachable through
        // either segmented window; alias when the two pages are equal.
        for(unsigned i=0;i<4;++i)b.write(0x4123+i*0x1000,0x60+i);
        b.write(0x8003,4);
        for(unsigned page=0;page<8;++page){b.write(0x8004,page|0xf8);b.write(0x6123,0x80+page);}
        for(unsigned page=0;page<8;++page){
            b.write(0x8005,page);assert(b.read(0x7123)==0x80+page);
            b.write(0x8004,page);assert(b.read(0x6123)==0x80+page);
            assert(b.dmaRead(0x6123)==0x80+page);++checks;
        }
        assert(b.read(0x4123)==0x80&&b.read(0x5123)==0x81);
        b.write(0x8003,0);assert(b.read(0x6123)==0x82&&b.read(0x7123)==0x83);
        b.write(0x8000,7);b.write(0x8003,2); // CHR alone must not remap DMA
        assert(b.dmaRead(0x8123)==b.read(0x8123)&&b.dmaRead(0xa123)==b.read(0xa123));
        b.write(0x8003,1); // MFT only: fixed ROM replaced by same EXRAM
        assert(b.dmaRead(0xc123)==0x80&&b.dmaRead(0xf123)==0x83);
        assert(b.read(0xc123)==rom(0x7c123)&&b.dmaRead(0x8123)==b.read(0x8123));
        b.write(0x8003,7);b.write(0x8004,6);b.write(0x8005,4);
        assert(b.dmaRead(0xe123)==0x86&&b.dmaRead(0xf123)==0x84);
        assert(b.dmaRead(0x8123)==rom(0x7c123)&&b.read(0x8123)==rom(0x1c123));
        // Check every CHR register value, both A7-selected windows and both
        // A12 mirrors; compute the physical ROM address by explicit bit layout.
        for(unsigned page=0;page<256;++page){
            b.write(0x8001,page);b.write(0x8002,255-page);
            for(unsigned a:{0xa000u,0xa07fu,0xa080u,0xa0ffu,0xa555u,0xafffu,0xb000u,0xbfffu}){
                unsigned reg=(a&0x80)?255-page:page;
                unsigned phys=0;for(unsigned i=1;i<8;++i)if(reg&(1u<<i))phys|=1u<<(i+11);
                phys|=a&0xf00;phys|=(reg&1)<<7;phys|=a&127;
                assert(b.dmaRead(a)==rom(phys));assert(b.read(a)==rom(7*0x4000+(a&0x3fff)));++checks;
            }
        }
        b.write(0x8007,0xff);b.write(0x9000,0xff);assert(c.selectedBank()==7);
        assert(c.bytes().size()==0x80000&&std::equal(c.bytes().begin(),c.bytes().end(),v.begin()+128));
        e.reset();assert(c.selectedBank()==0&&b.read(0x4123)==0&&b.read(0x7123)==0&&b.dmaRead(0xc123)==b.read(0xc123));
    }
    // Strict geometry, header size and option validation; v4 overrides old bits.
    for(unsigned invalid=0;invalid<6;++invalid){auto v=image(invalid==0?3:4);
        if(invalid==0)v[54]=2;
        if(invalid==1)v[65]=0x80;
        if(invalid==2)v[67]=2;
        if(invalid==3)v[69]=1;
        if(invalid==4)v[50]=4;
        if(invalid==5)v.resize(128+0x40000);
        assert(e.loadRomMemory(v.data(),v.size(),"unsupported synthetic",err));assert(!e.cartridge().supportedMapper());
    }
    auto v=image(4);v[53]=0;v[54]=0;assert(e.loadRomMemory(v.data(),v.size(),"v4 authoritative",err));assert(e.cartridge().supportedMapper());
    // Actual MARIA fetches through the bus: CPU sees a transparent ROM
    // byte at C100, while MFT makes a colored EXRAM byte visible to DMA.
    v[128+0x7c100]=0;assert(e.loadRomMemory(v.data(),v.size(),"MARIA SOUPER fixture",err));
    auto& b=e.bus();b.write(0x8003,1);b.write(0x4100,0x55);
    assert(b.read(0xc100)==0&&b.dmaRead(0xc100)==0x55);
    b.write(0x2c,0x18);b.write(0x30,0x40);b.write(0x1840,0);b.write(0x1841,0x18);b.write(0x1842,0x80);
    b.write(0x1880,0);b.write(0x1881,0x1f);b.write(0x1882,0xc1);b.write(0x1883,0);
    b.write(0x1884,0);b.write(0x1885,0);b.write(0x21,0x2f);b.write(0x3c,0x40);
    e.stepFrame();assert(e.framebuffer()[0]!=e.framebuffer()[8]&&e.framebuffer()[0]==e.framebuffer()[6]);
    b.write(0x8003,0);e.stepFrame();assert(e.framebuffer()[0]==e.framebuffer()[8]);
    // Preserve native BIOS overlay priority independently of MFT. This
    // synthetic firmware is used only to observe the decode, not boot/auth.
    std::vector<uint8_t> bios(4096,0x5b);assert(e.loadBiosMemory(bios.data(),bios.size(),err));
    e.setBiosEnabled(true);b.write(1,2);assert(b.mariaEnabled()&&b.biosOverlay());
    b.write(0x8003,1);b.write(0x7000,0x66);assert(b.read(0xf000)==0x5b&&b.dmaRead(0xf000)==0x5b);
    b.write(1,7);assert(!b.biosOverlay()&&b.dmaRead(0xf000)==0x66&&b.read(0xf000)!=0x66);
    printf("PASS CP99: %u bank/RAM/CHR checks, reset, header rejection and CPU/MARIA routing\n",checks);
}
