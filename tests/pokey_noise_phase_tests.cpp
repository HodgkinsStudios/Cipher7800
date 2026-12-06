#include "core/Pokey.hpp"
#include <array>
#include <cstdio>
using cipher7800::Pokey;
// Relative distribution test: each channel sees the same generator stream
// as channel 1, delayed by its physical position. Independent reference
// samples the documented recurrence into a time-indexed stream.
int main(){
 unsigned checks=0, failures=0;
 for(unsigned rate:{0u,1u})for(unsigned select:{0u,0x80u})for(unsigned mode:{0x80u,0xc0u,0x20u,0x40u,0u,0xa0u,0x60u})for(unsigned divisor:{0u,1u,7u}){
  std::array<Pokey,4> p;
  for(unsigned ch=0;ch<4;++ch){p[ch].reset();p[ch].write(8,select|rate);p[ch].write(ch*2,divisor);p[ch].write(ch*2+1,mode|15u);p[ch].write(9,0);}
  // History indexed by master clock. Negative-time samples are power-on ones.
  std::array<unsigned,3> s{{15,31,select?511u:131071u}};
  std::array<std::array<bool,3>,8196> h{};for(unsigned i=0;i<4;++i)h[i].fill(true);
  const unsigned first=rate?83u:24u,period=rate?114u:28u;
  std::array<bool,4> expected{};
  for(unsigned t=1;t<=8192;++t){
   s[0]=(s[0]>>1)|(((s[0]^(s[0]>>1))&1u)<<3);
   s[1]=(s[1]>>1)|(((s[1]^(s[1]>>2))&1u)<<4);
   s[2]=(s[2]>>1)|(((s[2]^(s[2]>>5))&1u)<<(select?8:16));
   h[t+3]={{bool(s[0]&1),bool(s[1]&1),bool((s[2]>>(select?0:1))&1)}};
   if(t==4)expected.fill(true);
   if(t>=first && (t-first)%period==0 && ((t-first)/period+1)%(divisor+1)==0){
    for(unsigned ch=0;ch<4;++ch){const auto bits=h[t+3-ch];if((mode&0x80)||bits[1])expected[ch]=(mode&0x20)?!expected[ch]:bits[(mode&0x40)?0:2];}
   }
   for(unsigned ch=0;ch<4;++ch){p[ch].tick(1);int want=(expected[ch]^(ch<2)?15:-15);++checks;if(p[ch].mixedAmplitude()!=want)++failures;}
  }
 }
 std::printf("POKEY relative noise phase: %u/%u passed; %u failed\n",checks-failures,checks,failures);return failures?1:0;
}
