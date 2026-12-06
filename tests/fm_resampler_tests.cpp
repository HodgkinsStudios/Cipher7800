// CP78: quantitative host-rate anti-alias and exact timing tests.
#include "core/FmResampler.hpp"
#include "core/Hardware.hpp"
#include "core/Ym2151.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace cipher7800;
constexpr double Pi=3.14159265358979323846;
struct Measurement{double gain,holdGain;unsigned samples,crossings;};
static Measurement measure(unsigned cpuClock,double tone){
 FmResampler filter;uint64_t fraction=0;unsigned samples=0,crossings=0;double squares=0,holdSquares=0;int current=0,previous=0;
 // One second of oscillator time; skip first 1/20 second to avoid initial
 // FIR transient. Independent analytic source at native OPM sample times.
 for(unsigned slot=1;slot<=cpuClock;++slot){
  if(!(slot%32)){current=int(std::lround(10000*std::sin(2*Pi*tone*slot/cpuClock)));filter.push(current);}
  fraction+=48000;if(fraction>=cpuClock){fraction-=cpuClock;int sample=filter.sample((slot*2)&63,fraction,48000);if(slot>cpuClock/20){squares+=double(sample)*sample;holdSquares+=double(current)*current;++samples;if(previous<=0&&sample>0)++crossings;previous=sample;}}
 }
 return {std::sqrt(2*squares/samples)/10000,std::sqrt(2*holdSquares/samples)/10000,samples,crossings};
}
static void patch(Ym2151& c,unsigned key){auto r=[&](unsigned reg,unsigned v){c.write(0,reg);c.write(1,v);};r(0x20,0xc7);r(0x28,key);for(unsigned o=0;o<32;o+=8){r(0x40+o,1);r(0x60+o,0);r(0x80+o,31);r(0xe0+o,15);}r(8,0x78);}
int main(){
 FmResampler f;for(unsigned i=0;i<100;++i)f.push(-12345);for(unsigned phase=0;phase<64;++phase){assert(f.sample(phase,0,48000)==-12345);assert(f.sample(phase,47999,48000)==-12345);}f.reset();assert(f.sample(0,1,48000)==0);
 for(unsigned cpu:{1789773u,1773447u})for(double hz:{440.,1000.,10000.,18000.,24500.,26000.}){
  auto result=measure(cpu,hz);printf("%s %5.0f Hz: FIR gain %.6f, hold gain %.6f, output samples %u, crossings %u\n",cpu==1789773u?"NTSC":"PAL ",hz,result.gain,result.holdGain,result.samples,result.crossings);
  assert(result.samples==45600||result.samples==45601);
  if(hz<=10000)assert(result.gain>0.99&&result.gain<1.01);
  else if(hz<=18000)assert(result.gain>0.94&&result.gain<1.01);
  else assert(result.gain<0.001&&result.holdGain>0.9);
  if(hz==440)assert(result.crossings>=417&&result.crossings<=419);
 }
 // Actual FM host pipeline partition invariance and reset/mute: source
 // oscillator, filter history, host fraction, and queued PCM are identical.
 Tia tia;tia.reset();Ym2151 a,b;a.reset(true);b.reset(true);patch(a,0x4a);patch(b,0x4a);AudioPipeline x,y;x.reset();y.reset();x.advance(100000,tia,nullptr,nullptr,&a);unsigned n=0;while(n<100000){unsigned k=std::min(100000-n,1+(n*37)%257);y.advance(k,tia,nullptr,nullptr,&b);n+=k;}assert(a.clocks()==b.clocks()&&a.samples()==b.samples()&&x.available()==y.available()&&x.clockFraction==y.clockFraction);std::vector<int16_t> l(x.available()),r(y.available());x.readSamples(l.data(),l.size());y.readSamples(r.data(),r.size());assert(l==r);assert(*std::max_element(l.begin(),l.end())-*std::min_element(l.begin(),l.end())>100);
 x.muted=true;x.advance(40000,tia,nullptr,nullptr,&a);l.resize(x.available());x.readSamples(l.data(),l.size());assert(std::all_of(l.begin(),l.end(),[](int v){return v==0;}));assert(a.clocks()==280000);x.muted=false;x.advance(40000,tia,nullptr,nullptr,&a);l.resize(x.available());x.readSamples(l.data(),l.size());assert(std::any_of(l.begin(),l.end(),[](int v){return v!=0;}));x.reset();a.reset(true);x.advance(40000,tia,nullptr,nullptr,&a);l.resize(x.available());x.readSamples(l.data(),l.size());assert(std::all_of(l.begin(),l.end(),[](int v){return v==0;}));
 // Direct and expansion OPM clocks stay coherent. Independent chips
 // mixed before FIR should double a single-chip output without clipping
 // for a sufficiently quiet patch.
 a.reset(true);b.reset(true);patch(a,0x4a);patch(b,0x4a);x.reset();y.reset();Ym2151 c;c.reset(true);patch(c,0x4a);auto attenuate=[](Ym2151& q){for(unsigned o=0;o<32;o+=8){q.write(0,0x60+o);q.write(1,40);}};attenuate(a);attenuate(b);attenuate(c);x.advance(40000,tia,nullptr,nullptr,&a,nullptr,&b);y.advance(40000,tia,nullptr,nullptr,&c);l.resize(x.available());r.resize(y.available());x.readSamples(l.data(),l.size());y.readSamples(r.data(),r.size());assert(l.size()==r.size());for(unsigned i=0;i<l.size();++i)assert(std::abs(int(l[i])-2*int(r[i]))<=1);
 puts("PASS CP78 FM resampling: NTSC/PAL passband, stopband, 440 Hz pitch, DC/phase, clock partition, actual OPM reset/mute, independent dual-chip mix");
}
