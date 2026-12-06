#include "core/Hardware.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
static unsigned period(const std::vector<bool>& bits){
 for(unsigned p=1;p<=511;++p){bool same=true;for(unsigned i=p;i<bits.size();++i)if(bits[i]!=bits[i-p]){same=false;break;}if(same)return p;}return 0;
}
static std::vector<int16_t> drain(AudioPipeline& a){std::vector<int16_t> v(a.available());assert(a.readSamples(v.data(),v.size())==v.size());return v;}
int main(){
 const std::array<unsigned,16> periods{{1,15,465,465,2,2,31,31,511,31,31,1,6,6,93,93}};
 for(unsigned mode=0;mode<16;++mode){TiaAudioChannel c;for(unsigned i=0;i<1024;++i)c.tick(0,mode);std::vector<bool> bits;for(unsigned i=0;i<2044;++i){bits.push_back(c.output());c.tick(0,mode);}assert(period(bits)==periods[mode]);unsigned high=0;for(unsigned i=0;i<periods[mode];++i)high+=bits[i];printf("AUDC %X period %u high %u\n",mode,period(bits),high);if(mode==0||mode==11)assert(high==1);if(mode==4||mode==5||mode==12||mode==13)assert(high*2==periods[mode]);if(mode==6||mode==10)assert(high==13||high==18);}
 // All 512 mode/divisor combinations: compare every divided transition
 // to the corresponding undivided circuit, including clocks in between.
 for(unsigned mode=0;mode<16;++mode)for(unsigned freq=0;freq<32;++freq){TiaAudioChannel slow,fast;for(unsigned t=0;t<1024;++t){for(unsigned j=0;j<freq;++j){slow.tick(freq,mode);assert(slow.state()==fast.state());}slow.tick(freq,mode);fast.tick(0,mode);assert(slow.state()==fast.state());assert(slow.divider()==0);}}
 // Live divider comparison, including a write behind the count.
 TiaAudioChannel c;for(unsigned i=0;i<20;++i)c.tick(31,4);assert(c.divider()==20);auto state=c.state();for(unsigned i=0;i<17;++i){c.tick(5,4);assert(c.state()==state);}c.tick(5,4);assert(c.divider()==0&&c.state()!=state);
 // AUDC changes retain the shared registers; volume changes are independent.
 TiaAudioChannel a,b;for(unsigned i=0;i<400;++i){a.tick(0,8);b.tick(0,8);}assert(a.state()==b.state());a.tick(0,1);b.tick(0,8);assert(a.state()!=b.state());a.reset();assert(a.state()==511&&a.output());
 for(unsigned clock:{1789773u,1773447u}){
  Tia tia;tia.reset();AudioPipeline x,y;x.cpuClock=y.cpuClock=clock;x.reset();y.reset();
  for(unsigned i=0;i<128;++i){tia.registers[0x15]=i&15; 
    tia.registers[0x16]=(i+5)&15;tia.registers[0x17]=i&31;tia.registers[0x18]=(i*3)&31;tia.registers[0x19]=i&15;tia.registers[0x1a]=(i*7)&15;
    x.advance(117,tia);for(unsigned j=0;j<117;++j)y.advance(1,tia);
  }assert(drain(x)==drain(y));assert(x.tiaArea==y.tiaArea&&x.clockFraction==y.clockFraction);
 }
 // Subsample DAC-style AUDV pulse, positive and negative phase, mute.
 Tia tia;tia.reset();AudioPipeline x;x.cpuClock=192000;x.reset();tia.registers[0x19]=15;x.advance(1,tia);tia.registers[0x19]=0;x.advance(3,tia);assert(drain(x)==std::vector<int16_t>{1800});
 x.muted=true;tia.registers[0x19]=15;x.advance(4,tia);assert(drain(x)==std::vector<int16_t>{0});x.muted=false;x.advance(4,tia);assert(drain(x)==std::vector<int16_t>{7200});
 puts("PASS CP85 TIA: 16 waveform periods, 512 mode/divider combinations, live comparator, shared state, NTSC/PAL partition invariance, AUDV pulse area and mute");
}
