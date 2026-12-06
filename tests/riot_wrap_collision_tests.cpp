// RIOT hardware: simultaneous timer underflow wins over read/write acknowledge.
#include "core/Hardware.hpp"
#include <cassert>
#include <cstdio>
using namespace cipher7800;
int main(){
 unsigned cases=0;
 for(unsigned div=0;div<4;++div)for(unsigned wraps:{1u,2u,4u})for(unsigned enable:{0u,8u})for(unsigned writing:{0u,1u})for(int offset:{-1,0,1}){
  Riot6532 r;r.reset();r.write(0x294+div+enable,0);
  const unsigned wrap=1+(wraps-1)*256;
  r.tick(unsigned(int(wrap)+offset));
  if(writing)r.write(0x294+div+enable,0x42);
  else {const auto value=r.read(0x284+enable);assert(value==(offset==0?0xff:offset==1?0xfe:0));}
  if(r.timerUnderflow!=(offset==0)){std::fprintf(stderr,"FAIL div=%u wrap=%u enable=%u write=%u offset=%d flag=%d\n",div,wraps,enable,writing,offset,r.timerUnderflow);return 1;}
  assert(r.irqActive()==(offset==0&&enable!=0));
  if(writing){assert(r.timerValue==0x42);r.tick(2);assert(r.timerValue==(offset==0||div==0?0x40:0x41));}
  if(offset==0){r.tick(1);r.read(0x284+enable);assert(!r.timerUnderflow&&!r.irqActive());}
  ++cases;
 }
 // Preserve a separate pending PA7 latch through a coincident timer write.
 Riot6532 r;r.reset();r.write(0x286,0);r.write(0x280,0);r.write(0x281,0x80);assert(r.pa7Flag);
 r.write(0x29d,0);r.tick(1);r.write(0x29d,7);assert(r.peek(0x285)==0xc0);assert(r.read(0x285)==0xc0);assert(r.peek(0x285)==0x80);
 std::printf("PASS CP83 RIOT: %u read/write collision cases, first/repeated wraps, four prescalers and independent PA7\n",cases);
}
