// CP76: distinct XBoard and later XM memory and audio profiles.
#include "core/Emulator.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace cipher7800;
static std::vector<uint8_t> cart(bool xm,unsigned audio=0){
 std::vector<uint8_t> v(128+49152,0xea);std::fill_n(v.begin(),128,0);v[0]=4;std::memcpy(v.data()+1,"ATARI7800",9);v[51]=0xc0;v[55]=v[56]=1;v[63]=xm;v[67]=audio;
 auto p=v.begin()+128;p[0]=0x19;p[0x2000]=0x39;p[0x4000]=0x59;
 p[0x8000]=0x4c;p[0x8001]=0;p[0x8002]=0xc0;p[0xbffc]=0;p[0xbffd]=0xc0;
 p[0xb008]=0x4c;p[0xb009]=0;p[0xb00a]=0xc0;
 return v;
}
int main(){
 Emulator e;std::string err;auto v=cart(false,2);assert(e.loadRomMemory(v.data(),v.size(),"expansion fixture",err)&&e.running());auto& b=e.bus();
 assert(e.expansionType()==1&&!b.expansion().attached());assert(b.read(0x4000)==0x19);
 e.setExpansionPolicy(2);assert(e.expansionType()==2&&b.expansion().attached()&&!b.expansion().ym().present());
 for(unsigned bank=0;bank<8;++bank){b.write(0x470,8|bank);assert(b.read(0x470)==0xff);for(unsigned offset=0;offset<0x4000;++offset)b.write(0x4000+offset,uint8_t((offset*13+bank*31)^(offset>>8)));}
 unsigned xbytes=0;for(unsigned bank=0;bank<8;++bank){b.write(0x47f,8|bank);for(unsigned offset=0;offset<0x4000;++offset){const auto value=uint8_t((offset*13+bank*31)^(offset>>8));assert(b.read(0x4000+offset)==value&&b.dmaRead(0x4000+offset)==value);++xbytes;}}
 b.write(0x470,0);assert(b.read(0x4000)==0x19&&b.read(0x6000)==0x39);b.write(0x470,8|7);assert(b.read(0x4000)==217); // bank persists after disable
 // Separate board and cartridge POKEY state, documented XBoard passthrough @460.
 b.write(0x470,0x10);b.write(0x45f,0);b.write(0x46f,3);e.stepFrame();assert(b.read(0x45a)==0xff&&b.read(0x46a)!=0xff);
 b.write(0x45f,3);b.write(0x46f,0);e.stepFrame();assert(b.read(0x45a)!=0xff&&b.read(0x46a)==0xff);assert(b.dmaRead(0x45a)==0xff);
 e.reset();assert(b.read(0x4000)==0x19&&e.expansionType()==2);b.write(0x470,8);assert(b.read(0x4000)==0);
 // Auto-select XM from passthrough bit; both direct chip and expansion FM
 // physically have independent state, but XM owns its low I/O window.
 v=cart(true,8);e.setExpansionPolicy(0);assert(e.loadRomMemory(v.data(),v.size(),"XM fixture",err)&&e.expansionType()==3&&b.expansion().ym().present()&&b.ym2151().present());
 assert(b.read(0x461)==0xff&&b.read(0x450)==0xff&&b.read(0x4000)==0x19);b.write(0x461,7);assert(b.expansion().ym().read(1)==0);
 unsigned xmbytes=0;for(unsigned bank=0;bank<16;++bank){b.write(0x470,0x64);b.write(0x478,bank|(bank<<4));for(unsigned offset=0;offset<0x2000;++offset)b.write(0x4000+offset,uint8_t((offset*7+bank*17)^(offset>>8)));}
 for(unsigned bank=0;bank<16;++bank){const unsigned other=(bank+5)&15;b.write(0x478,bank|(other<<4));b.write(0x47c,other|(bank<<4));for(unsigned offset=0;offset<0x2000;++offset){const uint8_t x=uint8_t((offset*7+bank*17)^(offset>>8)),y=uint8_t((offset*7+other*17)^(offset>>8));assert(b.read(0x4000+offset)==x&&b.read(0x6000+offset)==y&&b.dmaRead(0x4000+offset)==y&&b.dmaRead(0x6000+offset)==x);++xmbytes;}}
 // Each window individually enabled; forced A8 read offset doesn't change writes.
 b.write(0x478,0x21);b.write(0x47c,0x21);b.write(0x470,0x24);b.write(0x4000,0x12);b.write(0x4100,0x34);assert(b.read(0x6000)==0x39);b.write(0x470,0x25);assert(b.read(0x4000)==0x34&&b.dmaRead(0x4000)==0x34);b.write(0x4000,0x56);assert(b.read(0x4000)==0x34);b.write(0x470,0x24);assert(b.read(0x4000)==0x56);
 b.write(0x470,0x44);assert(b.read(0x4000)==0x19);b.write(0x6000,0x71);b.write(0x6100,0x72);b.write(0x470,0x46);assert(b.read(0x6000)==0x72&&b.dmaRead(0x6000)==0x72);
 b.write(0x472,2);b.write(0x6100,0x99);assert(b.read(0x6000)==0x72);b.write(0x472,1);b.write(0x4000,0xaa);b.write(0x8000,0xbb);b.write(0xffff,0xcc);assert(b.read(0x4000)==0xaa&&b.dmaRead(0x8000)==0xbb&&b.read(0xffff)==0xcc);b.write(0x472,3);b.write(0xffff,0xdd);assert(b.read(0xffff)==0xcc);b.write(0x472,0);b.write(0x470,4);assert(b.read(0x8000)==0x59);
 // Independent CPU vs MARIA page fetch in actual display pipeline.
 b.write(0x470,0x24);b.write(0x478,3);b.write(0x4000,0x00);b.write(0x478,4);b.write(0x4000,0xff);b.write(0x478,3);b.write(0x47c,4);
 b.write(0x2c,0x18);b.write(0x30,0x40);b.write(0x1840,0);b.write(0x1841,0x18);b.write(0x1842,0x80);b.write(0x1843,15);b.write(0x1844,0x18);b.write(0x1845,0xc0);
 b.write(0x1880,0);b.write(0x1881,0x1f);b.write(0x1882,0x40);b.write(0x1883,0);b.write(0x1884,0);b.write(0x1885,0);b.write(0x23,0x0f);b.write(0x3c,0x40);e.stepFrame();assert(b.read(0x4000)==0&&b.dmaRead(0x4000)==0xff&&e.framebuffer()[0]==0xffffffffu);b.write(0x47c,3);e.stepFrame();assert(e.framebuffer()[0]==0xff000000u);
 // XM bit7 maps chip on/off (not a sticky magic-value latch). Separate direct FM untouched.
 b.write(0x470,0x94);b.write(0x460,0x10);b.write(0x461,255);assert(b.read(0x461)&128);assert(b.ym2151().read(1)==0);assert(b.dmaRead(0x461)==0xff);b.write(0x470,4);assert(b.read(0x461)==0xff);const auto clocks=b.expansion().ym().clocks();e.stepFrame();assert(b.expansion().ym().clocks()>clocks&&!(b.expansion().ym().read(1)&128));b.write(0x470,0x84);assert(b.read(0x461)==0);
 b.write(0x470,0x94);b.write(0x45f,0);e.stepFrame();assert(b.read(0x45a)==0xff);b.write(0x45f,3);e.stepFrame();assert(b.read(0x45a)!=0xff);
 // Attached firmware and its SRAM use XM HSC select, bytes survive disable/reset.
 std::array<uint8_t,4096> hsc{};hsc[0]=0x5a;assert(e.loadHscMemory(hsc.data(),hsc.size(),err));assert(b.read(0x3000)!=0x5a);b.write(0x470,0x0c);assert(b.read(0x3000)==0x5a);b.write(0x1000,0x77);assert(b.dmaRead(0x1000)==0x77);b.write(0x470,4);assert(b.read(0x1000)!=0x77);e.reset();b.write(0x470,0x0c);assert(b.read(0x1000)==0x77);
 // BIOS pre-native mode cannot select expansion; synthetic boot performs
 // real INPTCTRL writes before the subsequent native control write.
 std::vector<uint8_t> bios(4096,0xea);const uint8_t boot[]={0xa9,2,0x85,1,0xa9,7,0x85,1};std::copy(std::begin(boot),std::end(boot),bios.begin());bios[0xffc]=0;bios[0xffd]=0xf0;assert(e.loadBiosMemory(bios.data(),bios.size(),err));assert(!b.mariaEnabled()&&!b.expansion().ramMapped(0x4000));for(int i=0;i<4;++i)e.stepInstruction();assert(b.mariaEnabled()&&!b.biosOverlay());b.write(0x470,0x24);assert(b.expansion().ramMapped(0x4000));e.stepFrame();assert(e.nativeEntryFrame()&&!e.cpu().halted);e.setBiosEnabled(false);assert(e.expansionType()==3);e.setExpansionPolicy(1);assert(!b.expansion().attached()&&b.ym2151().present()&&b.ymMapped(0x461));
 // Real 6502 writes to XM control, YM latch, and busy-poll loop.
 v=cart(true);auto p=v.begin()+128+0x8000;
 const uint8_t code[]={0x78,0xa9,0x84,0x8d,0x70,4,0xa9,0x20,0x8d,0x60,4,0xa9,0xc7,0x8d,0x61,4,0x2c,0x61,4,0x30,0xfb,0xa9,0x5a,0x8d,0x01,0x18,0x4c,0x19,0xc0};
 std::copy(std::begin(code),std::end(code),p);
 e.setExpansionPolicy(0);assert(e.loadRomMemory(v.data(),v.size(),"XM CPU FM",err));e.stepFrame();assert(e.nativeEntryFrame()&&!e.cpu().halted&&b.read(0x1801)==0x5a&&b.expansion().ymMapped(0x461));
 auto fmReg=[&](unsigned r,unsigned data){b.write(0x460,r);b.write(0x461,data);};
 fmReg(0x20,0xc7);fmReg(0x28,0x4a);for(unsigned o=0;o<32;o+=8){fmReg(0x40+o,1);fmReg(0x60+o,0);fmReg(0x80+o,31);fmReg(0xe0+o,15);}fmReg(8,0x78);
 e.stepFrame();std::vector<int16_t> pcm(e.audioAvailable());e.readAudio(pcm.data(),pcm.size());const auto extrema=std::minmax_element(pcm.begin(),pcm.end());assert(*extrema.second-*extrema.first>100);
 printf("PASS CP76 expansion: %u XBoard bytes and %u XM bytes per full SRAM sweep, CPU/DMA page separation, MARIA pixels, independent audio, HSC gating/persistence, flat RAM, protection, BIOS/native reset and override\n",xbytes,xmbytes);
}
