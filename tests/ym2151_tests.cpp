// CP75: independently specified OPM bus/timer and synthesis fixtures.
#include "core/Emulator.hpp"
#include "core/Ym2151.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace cipher7800;
static void reg(Ym2151& c,unsigned r,unsigned v){c.write(0,r);c.write(1,v);}
static void patch(Ym2151& c,unsigned ch,unsigned alg,unsigned pan){
 reg(c,0x20+ch,pan|alg);reg(c,0x28+ch,0x4a);reg(c,0x30+ch,0);
 for(unsigned o=0;o<32;o+=8){reg(c,0x40+o+ch,1);reg(c,0x60+o+ch,o==24?0:24);reg(c,0x80+o+ch,31);reg(c,0xa0+o+ch,0);reg(c,0xc0+o+ch,0);reg(c,0xe0+o+ch,15);}
 reg(c,8,0x78|ch);
}
static std::vector<uint8_t> fixture(unsigned version,unsigned audio,unsigned irq,unsigned legacy=0){
 std::vector<uint8_t> rom(128+16384,0xea);std::fill_n(rom.begin(),128,0);rom[0]=version;std::memcpy(rom.data()+1,"ATARI7800",9);rom[51]=0x40;rom[53]=legacy>>8;rom[54]=legacy;rom[55]=rom[56]=1;rom[67]=audio;rom[69]=irq;
 auto p=rom.begin()+128;
 // Timer A interrupt after CLI, then handler disables/clears it.
 const uint8_t main[]={0x78,0xa9,0x10,0x8d,0x60,4,0xa9,0xff,0x8d,0x61,4,
 0x2c,0x61,4,0x30,0xfb,0xa9,0x11,0x8d,0x60,4,0xa9,3,0x8d,0x61,4,
 0x2c,0x61,4,0x30,0xfb,0xa9,0x14,0x8d,0x60,4,0xa9,5,0x8d,0x61,4,0x58,
 0x85,0x24,0x4c,0x27,0xc0}; // WSYNC loop at C027
 std::copy(std::begin(main),std::end(main),p);
 const uint8_t handler[]={0xee,0,0x18,0x2c,0x61,4,0x30,0xfb,0xa9,0x14,0x8d,0x60,4,0xa9,0x10,0x8d,0x61,4,0x40};
 std::copy(std::begin(handler),std::end(handler),p+0x100);
 p[0x3ffa]=p[0x3ffe]=0;p[0x3ffb]=p[0x3fff]=0xc1;p[0x3ffc]=0;p[0x3ffd]=0xc0;
 // Synthetic BIOS switches to native, disables overlay at F008.
 p[0x3008]=0x4c;p[0x3009]=0;p[0x300a]=0xc0;
 return rom;
}
int main(){
 Ym2151 c;assert(!c.present()&&c.read(1)==255);c.tick(100);assert(c.clocks()==0);
 c.reset(true);assert(c.read(0)==255&&c.read(1)==0);c.write(0,0x20);assert(c.read(1)==0);c.write(1,0xc7);assert(c.read(1)&128);c.tick(63);assert(c.read(1)&128);c.tick(1);assert(!(c.read(1)&128));
 c.reset(true);reg(c,0x10,255);c.tick(64);reg(c,0x11,3);c.tick(64);reg(c,0x14,5);c.tick(63);assert(!(c.read(1)&1)&&!c.irqActive());c.tick(1);assert((c.read(1)&1)&&c.irqActive());reg(c,0x14,0x15);assert(!(c.read(1)&1)&&!c.irqActive());c.tick(64);assert((c.read(1)&1)&&c.irqActive());reg(c,0x14,0x10);c.tick(256);assert(!(c.read(1)&1)&&!c.irqActive());reg(c,0x14,1);c.tick(128);assert(!(c.read(1)&1)&&!c.irqActive());
 c.reset(true);reg(c,0x12,255);c.tick(64);reg(c,0x14,0x0a);c.tick(959);assert(!(c.read(1)&2));c.tick(1);assert((c.read(1)&2)&&c.irqActive());reg(c,0x14,0x2a);assert(!(c.read(1)&2));c.tick(1023);assert(!(c.read(1)&2));c.tick(1);assert(c.read(1)&2);c.reset(true);assert(c.read(1)==0&&c.clocks()==0&&c.samples()==0&&!c.irqActive());
 unsigned tested=0;for(unsigned ch=0;ch<8;++ch)for(unsigned alg=0;alg<8;++alg)for(unsigned pan:{0x40u,0x80u}){
  c.reset(true);patch(c,ch,alg,pan);int lo=0,hi=0;for(unsigned n=0;n<2048;++n){c.tick(64);int value=pan==0x40?c.left():c.right();assert((pan==0x40?c.right():c.left())==0);lo=std::min(lo,value);hi=std::max(hi,value);}assert(hi>100&&lo< -100);reg(c,8,ch);c.tick(64*20000);assert(std::abs(c.left())<16&&std::abs(c.right())<16);++tested;
 }
 Ym2151 a,b;a.reset(true);b.reset(true);patch(a,7,7,0xc0);patch(b,7,7,0xc0);reg(a,0x0f,0x9f);reg(b,0x0f,0x9f);for(unsigned n=0;n<200;++n){a.tick(193);for(unsigned i=0;i<193;++i)b.tick(1);assert(a.left()==b.left()&&a.right()==b.right()&&a.read(1)==b.read(1)&&a.samples()==b.samples());}assert(a.clocks()==38600&&a.samples()==603);
 c.reset(true);patch(c,0,7,0xc0);reg(c,8,8);unsigned crossings=0;int prev=0;for(unsigned n=0;n<55930;++n){c.tick(64);int v=c.left();if(prev<=0&&v>0)++crossings;prev=v;}printf("OPM A4 positive zero crossings in ~1s: %u\n",crossings);assert(crossings>=430&&crossings<=450);
 std::string err;for(unsigned wired:{0u,4u})for(bool biosMode:{false,true}){
  Emulator em;auto rom=fixture(4,8,wired);assert(em.loadRomMemory(rom.data(),rom.size(),"OPM fixture",err)&&em.running());
  if(biosMode){std::vector<uint8_t> bios(4096,0xea);const uint8_t boot[]={0xa9,2,0x85,1,0xa9,7,0x85,1};std::copy(std::begin(boot),std::end(boot),bios.begin());bios[0xffc]=0;bios[0xffd]=0xf0;assert(em.loadBiosMemory(bios.data(),bios.size(),err));assert(!em.bus().ymMapped(0x461));}
  em.stepFrame();printf("wired=%u bios=%d marker=%u clocks=%llu pc=%04x stalls=%llu\n",wired,biosMode,em.bus().read(0x1800),(unsigned long long)em.bus().ym2151().clocks(),em.cpu().pc,(unsigned long long)em.frameTiming().wsyncStalls);
  assert(!em.cpu().halted&&em.bus().ymMapped(0x461)&&em.nativeEntryFrame());assert(em.bus().read(0x1800)==(wired?1:0));assert(em.bus().ym2151().clocks()==59702&&em.bus().ym2151().samples()==59702/64&&em.frameTiming().wsyncStalls);
  patch(em.bus().ym2151(),0,7,0xc0);em.stepFrame();std::vector<int16_t> pcm(em.audioAvailable());em.readAudio(pcm.data(),pcm.size());auto mm=std::minmax_element(pcm.begin(),pcm.end());assert(*mm.second-*mm.first>100);em.setAudioMuted(true);em.stepFrame();pcm.resize(em.audioAvailable());em.readAudio(pcm.data(),pcm.size());assert(std::all_of(pcm.begin(),pcm.end(),[](auto x){return x==0;}));assert(em.bus().ym2151().clocks()>59702*2);
  em.reset();assert(em.bus().ym2151().read(1)==0&&em.bus().ym2151().samples()==0);
 }
 Emulator em;for(unsigned audio:{0u,3u,8u,11u,32u,6u}){auto rom=fixture(4,audio,0,0x0800);assert(em.loadRomMemory(rom.data(),rom.size(),"header precedence",err));assert(em.running()==(audio<32&&audio!=6));assert(em.cartridge().hasYm2151()==bool(audio&8));assert(em.cartridge().hasSecondPokey()==((audio&7)==3));}
 auto rom=fixture(3,0,0,0x0800);assert(em.loadRomMemory(rom.data(),rom.size(),"legacy FM",err)&&em.running()&&em.bus().ym2151().present());em.setRegionPolicy(2);em.stepFrame();assert(em.bus().ym2151().clocks()==71052);
 printf("PASS CP75 YM2151: timers A/B, busy/IRQ, %u channel/algorithm/pan cases, noise clock partition, A4 frequency, real 6502/BIOS gate, WSYNC clocks, PCM/mute, header precedence\n",tested);
}
