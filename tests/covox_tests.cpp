#include "core/Emulator.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace cipher7800;
static std::vector<uint8_t> fixture(unsigned audio,unsigned version=4){
 std::vector<uint8_t> rom(128+16384,0xea);std::fill_n(rom.begin(),128,0);rom[0]=version;std::memcpy(rom.data()+1,"ATARI7800",9);rom[51]=0x40;rom[55]=rom[56]=1;rom[67]=audio;
 auto p=rom.begin()+128;const uint8_t main[]={0x78,0xa9,0xff,0x8d,0x30,4,0x85,0x24,0xa9,0x00,0x8d,0x30,4,0x85,0x24,0x4c,1,0xc0};std::copy(std::begin(main),std::end(main),p);
 p[0x3ffa]=p[0x3ffc]=p[0x3ffe]=0;p[0x3ffb]=p[0x3ffd]=p[0x3fff]=0xc0;p[0x3008]=0x4c;p[0x3009]=0;p[0x300a]=0xc0;return rom;
}
int main(){
 std::string err;unsigned cases=0;for(unsigned a:{0u,16u,17u,18u,19u,20u,21u,24u,27u,32u,48u,22u}){
  Emulator e;auto rom=fixture(a);assert(e.loadRomMemory(rom.data(),rom.size(),"DAC fixture",err));bool valid=a<32&&(a&7)<=5;assert(e.running()==valid);if(!valid)continue;
  assert(e.bus().covoxMapped(0x430)==bool(a&16));assert(!e.bus().covoxMapped(0x431));assert(e.bus().covoxAmplitude()==0);for(unsigned v=0;v<256;++v){e.bus().write(0x430,v);assert(e.bus().covoxAmplitude()==((a&16)?(int(v)-128)*128:0));assert(e.bus().read(0x430)==255&&e.bus().dmaRead(0x430)==255);e.bus().write(0x431,255-v);assert(e.bus().covoxAmplitude()==((a&16)?(int(v)-128)*128:0));}e.reset();assert(e.bus().covoxAmplitude()==0);++cases;
 }
 for(bool biosMode:{false,true})for(unsigned region:{1u,2u}){Emulator e;auto rom=fixture(16);assert(e.loadRomMemory(rom.data(),rom.size(),"DAC CPU fixture",err));e.setRegionPolicy(region);if(biosMode){std::vector<uint8_t> bios(4096,0xea);const uint8_t boot[]={0xa9,2,0x85,1,0xa9,7,0x85,1};std::copy(std::begin(boot),std::end(boot),bios.begin());bios[0xffc]=0;bios[0xffd]=0xf0;assert(e.loadBiosMemory(bios.data(),bios.size(),err));assert(!e.bus().covoxMapped(0x430));e.bus().write(0x430,255);assert(e.bus().covoxAmplitude()==0);}e.stepFrame();assert(!e.cpu().halted&&e.nativeEntryFrame()&&e.frameTiming().wsyncStalls);std::vector<int16_t> pcm(e.audioAvailable());e.readAudio(pcm.data(),pcm.size());auto mm=std::minmax_element(pcm.begin(),pcm.end());assert(*mm.first==-16384&&*mm.second==16256);e.setAudioMuted(true);e.stepFrame();pcm.resize(e.audioAvailable());e.readAudio(pcm.data(),pcm.size());assert(std::all_of(pcm.begin(),pcm.end(),[](auto v){return v==0;}));++cases;}
 {Emulator e;auto rom=fixture(16,3);assert(e.loadRomMemory(rom.data(),rom.size(),"legacy",err)&&e.running()&&!e.bus().covoxMapped(0x430));}
 // Exact host interval average; an individual one-clock pulse is not lost.
 Tia tia;tia.reset();AudioPipeline a,b;a.reset();b.reset();a.cpuClock=b.cpuClock=192000;a.sampleRate=b.sampleRate=48000;
 auto advance=[&](AudioPipeline& p,unsigned n,int v){p.advance(n,tia,nullptr,nullptr,nullptr,nullptr,nullptr,v);};advance(a,1,16000);advance(a,3,0);int16_t out=0;assert(a.readSamples(&out,1)==1&&out==4000);advance(a,1,-16000);advance(a,3,0);assert(a.readSamples(&out,1)==1&&out==-4000);
 a.reset();a.cpuClock=b.cpuClock=1789773;advance(a,1000,12345);for(int i=0;i<1000;i++)advance(b,1,12345);std::vector<int16_t> x(a.available()),y(b.available());a.readSamples(x.data(),x.size());b.readSamples(y.data(),y.size());assert(x==y&&std::all_of(x.begin(),x.end(),[](auto v){return v==12345;}));
 printf("PASS CP79 COVOX: %u header/CPU cases, 256 latch values per mapping, no alias/readback, BIOS gating, NTSC/PAL PCM, WSYNC, mute, signed sub-sample pulse area and exact clock partition\n",cases);
}
