// CP105: independently scheduled 1.5-clock HPF propagation and exact PCM area.
#include "core/Pokey.hpp"
#include "core/Hardware.hpp"
#include <algorithm>
#include <cstdio>
#include <vector>
using namespace cipher7800;
static void setup(Pokey& p,unsigned ch){
 p.reset();p.write(ch*2,ch?1:4);p.write(ch*2+1,0xaf);p.write((ch+2)*2,ch?0:2);
 p.write(8,ch?2:0x64);p.write(9,0);
}
static void retune(Pokey& p,unsigned ch){p.write((ch+2)*2,ch?1:4);}
// In case 0: low clock 12,20,28,... high clock 10,18,26,... .
// Case 1: low clock 52,108,164,... high clock 24,80,136,... .
static int expected(unsigned h,unsigned ch){
 if(h<8)return 15; // power-on false, HPF latch true
 const unsigned lo=ch?104:24, hi=ch?48:20, period=ch?112:16;
 const auto low=[&](unsigned t){return t<lo || (((t-lo)/period)&1u)!=0;};
 bool latch=true;
 if(h>=hi+3){const unsigned event=hi+((h-hi-3)/period)*period;latch=low(event);}
 return (low(h)^latch)?15:-15;
}
static int midpoint(const Pokey& p){
#ifdef CP104_PARENT
 return p.mixedAmplitude();
#else
 return p.mixedAmplitude(true);
#endif
}
int main(){
 unsigned checks=0, failures=0;
 auto check=[&](bool b){++checks;if(!b)++failures;};
 for(unsigned ch:{0u,1u}){
  Pokey p;setup(p,ch);
  for(unsigned t=0;t<2048;++t){if(t==5)retune(p,ch);check(p.mixedAmplitude()==expected(t*2,ch));check(midpoint(p)==expected(t*2+1,ch));p.tick(1);}
  for(unsigned clock:{144000u,192000u,1789773u,1773447u})for(unsigned rate:{44100u,48000u,96000u}){
   Tia tia;tia.reset();AudioPipeline a;a.cpuClock=clock;a.sampleRate=rate;a.reset();setup(p,ch);
   // The host sample overlaps two independent half-cycle held values.
   for(unsigned t=0;t<2048;++t){if(t==5)retune(p,ch);a.advance(1,tia,&p);}
   std::vector<int16_t> actual(a.available());a.readSamples(actual.data(),actual.size());
   unsigned index=0;
   for(uint64_t t=0;t+2*clock<=4096ull*rate;t+=2*clock){
    const uint64_t end=t+2*clock;int64_t area=0;
    for(uint64_t i=t/rate;i<=(end-1)/rate;++i)area+=int64_t(expected(unsigned(i),ch))*240*int64_t(std::min(end,(i+1)*rate)-std::max(t,i*rate));
    check(index<actual.size()&&actual[index]==int16_t(area/(2*clock)));++index;
   }
   check(index==actual.size());
  }
 }
 // All three POKEYs contribute independently at midpoint. 144/96 kHz
 // gives 1.5 master clocks/sample, including exact midpoint boundaries.
 {
  Tia tia;tia.reset();AudioPipeline a;a.cpuClock=144000;a.sampleRate=96000;a.reset();
  Pokey p,q,r;setup(p,0);setup(q,1);setup(r,0);
  for(unsigned t=0;t<512;++t){if(t==5){retune(p,0);retune(q,1);retune(r,0);}a.advance(1,tia,&p,&q,nullptr,&r);}
  std::vector<int16_t> actual(a.available());a.readSamples(actual.data(),actual.size());
  unsigned n=0;
  for(unsigned h=0;h+3<=1024;h+=3){int sum=0;for(unsigned i=h;i<h+3;++i)sum+=2*expected(i,0)+expected(i,1);check(n<actual.size()&&actual[n]==sum*240/3);++n;}
  check(n==actual.size());
 }
 // Disable and re-enable during a pending changed sample: cancel the old
 // event; latch must remain forced high until the next new filter clock.
 Pokey p;setup(p,0);p.tick(5);retune(p,0);p.tick(14); // t=19: midpoint update due
 check(p.mixedAmplitude()==15);check(midpoint(p)==-15);
 p.write(8,0x60);p.write(8,0x64);check(midpoint(p)==15);p.tick(1);check(p.mixedAmplitude()==-15);
 // Reset while queued must not leak into new cartridge.
 setup(p,0);p.tick(5);retune(p,0);p.tick(14);p.reset();p.write(1,0x1f);check(p.mixedAmplitude()==15&&midpoint(p)==15);
 std::printf("POKEY HPF propagation/PCM: %u/%u passed, %u failed\n",checks-failures,checks,failures);return failures?1:0;
}
