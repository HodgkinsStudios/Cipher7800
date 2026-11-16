#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using namespace cipher7800;
static void setup(Pokey& p,uint8_t ctl){
 p.reset(); p.write(0,3);p.write(1,0xaf);
 p.write(2,6);p.write(3,0xaf);
 p.write(4,1);p.write(5,0xa0);
 p.write(6,1);p.write(7,0xa0);
 p.write(8,ctl);
}
int main(){
 Pokey original,filtered,repeat;
 setup(original,0x20);setup(filtered,0x26);setup(repeat,0x26);
 unsigned changed=0,nonzero=0;
 for(unsigned i=0;i<5000;++i){
  original.tick(1);filtered.tick(1);repeat.tick(1);
  const int unfiltered=original.mixedAmplitude();
  const int filteredSample=filtered.mixedAmplitude();
  assert(filteredSample==repeat.mixedAmplitude());
  changed+=unfiltered!=filteredSample;
  nonzero+=filteredSample!=0;
 }
 assert(changed>200 && nonzero>0 && nonzero<5000);
 std::printf("PASS CP18 POKEY digital HPF samples: changed=%u nonzero=%u\n",changed,nonzero);
}
