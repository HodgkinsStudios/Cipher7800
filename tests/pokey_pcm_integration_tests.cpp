// CP100: held digital POKEY level -> exact host-sample interval integration.
#include "core/Hardware.hpp"
#include "core/Pokey.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
static std::vector<int16_t> drain(AudioPipeline& a){std::vector<int16_t> r(a.available());assert(a.readSamples(r.data(),r.size())==r.size());return r;}
static void setup(Pokey& p,unsigned n,unsigned control){p.reset();p.write(0,n);p.write(1,0xaf);p.write(4,n+2);p.write(5,0xa3);p.write(8,control);p.write(9,0);}
int main(){
 Tia tia;tia.reset();AudioPipeline a;a.cpuClock=192000;a.reset();Pokey p;p.reset();
 // One master clock of odd volume is preserved, not rounded away.
 p.write(1,0x11);a.advance(1,tia,&p);p.write(1,0);a.advance(3,tia,&p);assert(drain(a)==std::vector<int16_t>{60});
 // Negative raw level; STIMER produces an inverted low channel.
 p.reset();p.write(1,0xa1);p.write(9,0);p.tick(4);assert(p.mixedAmplitude()==-1);
 a.advance(1,tia,&p);p.write(1,0);a.advance(3,tia,&p);assert(drain(a)==std::vector<int16_t>{-60});
 // Three independent chips retain odd amplitudes and combine before clipping.
 Pokey q,r;p.reset();q.reset();r.reset();p.write(1,0x11);q.write(1,0x13);r.write(1,0x15);
 a.advance(4,tia,&p,&q,nullptr,&r);assert(drain(a)==std::vector<int16_t>{2160});
 a.muted=true;a.advance(4,tia,&p,&q,nullptr,&r);assert(drain(a)==std::vector<int16_t>{0});a.muted=false;
 a.advance(4,tia,&p,&q,nullptr,&r);assert(drain(a)==std::vector<int16_t>{2160});
 // Independent interval-overlap reference. Record held levels at every
 // master-clock boundary and midpoint, then integrate by intersecting each source
 // interval and each target interval in integer common-denominator time.
 unsigned cases=0;
 for(unsigned cpuClock:{1789773u,1773447u,192000u})for(unsigned rate:{44100u,48000u,96000u})for(unsigned control:{0u,0x40u,0x60u,0x64u,0x78u}){
   AudioPipeline x,y;x.cpuClock=y.cpuClock=cpuClock;x.sampleRate=y.sampleRate=rate;x.reset();y.reset();
   Pokey xp,yp,ref;setup(xp,3,control);setup(yp,3,control);setup(ref,3,control);
   const unsigned clocks=2400;std::vector<int> levels;
   for(unsigned t=0;t<clocks;++t){levels.push_back(ref.mixedAmplitude()*240);levels.push_back(ref.mixedAmplitude(true)*240);ref.tick(1);y.advance(1,tia,&yp);}
   for(unsigned remaining=clocks;remaining;){const unsigned n=std::min(remaining,73u);x.advance(n,tia,&xp);remaining-=n;}
   std::vector<int16_t> expected;
   for(uint64_t t=0;t+2*cpuClock<=2*uint64_t(clocks)*rate;t+=2*cpuClock){
     int64_t area=0;const uint64_t end=t+2*cpuClock;
     for(uint64_t i=t/rate;i<=(end-1)/rate;++i){const auto overlap=std::min(end,(i+1)*rate)-std::max(t,i*rate);area+=int64_t(levels[i])*int64_t(overlap);}
     expected.push_back(int16_t(area/(2*cpuClock)));
   }
   assert(drain(x)==expected&&drain(y)==expected);assert(x.clockFraction==y.clockFraction&&x.pokeyArea==y.pokeyArea);++cases;
 }
 // Reset clears partial area: no residual from a previous cartridge.
 a.reset();p.write(1,0x1f);a.advance(1,tia,&p);a.reset();a.advance(4,tia);assert(drain(a)==std::vector<int16_t>{0});
 printf("PASS CP100: signed sub-sample pulses, three chips, mute/reset, %u exact interval/partition cases\n",cases);
}
