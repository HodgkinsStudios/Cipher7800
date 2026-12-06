#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
// Independent polynomial arithmetic (Altirra HW Reference Appendix A):
// x^17+x^12+1. Scatter recurrence in GF(2), separate from the core's gather LFSR.
static unsigned mul(unsigned a,unsigned b){unsigned r=0;while(b){if(b&1)r^=a;b>>=1;a<<=1;if(a&0x20000u)a^=0x21001u;}return r;}
static unsigned power(unsigned n){unsigned r=1,a=2;while(n){if(n&1)r=mul(r,a);n>>=1;a=mul(a,a);}return r;}
static unsigned visible(unsigned state){unsigned v=state<<8;for(int i=0;i<8;++i){v>>=1;if(v&0x80u)v^=(1u<<24)|(1u<<19);}return v&255u;}
int main(){
 Pokey p;p.reset();p.write(15,0);p.tick(17);p.write(15,3);
 unsigned s=mul(0x1ffffu,power(4)),invX=power(131070);
 for(unsigned i=0;i<131071;++i){assert(p.read(10)==visible(s));p.tick(1);s=mul(s,invX);}
 assert(p.read(10)==255);
 // Synchronized equal-frequency channels 1+3 cancel in centered PCM;
 // channels 1+2 add. Volume-only overrides XOR and always adds.
 Pokey cancel,add;cancel.reset();add.reset();
 for(auto*q:{&cancel,&add}){q->write(15,0);q->write(0,3);q->write(2,3);q->write(4,3);q->write(1,0xaf);q->write(9,0);q->tick(4);q->write(15,3);}
 cancel.write(5,0xaf);add.write(3,0xaf);
 for(unsigned t=0;t<4096;++t){assert(cancel.mixedAmplitude()==0);assert(add.mixedAmplitude()==30||add.mixedAmplitude()==-30);cancel.tick(1);add.tick(1);}
 cancel.write(1,0x1f);cancel.write(5,0x1f);assert(cancel.mixedAmplitude()==30);
 // HPF XOR stays at digital zero when a faster high channel samples a
 // static lower channel; old signed subtraction produced a false zero PCM.
 Pokey hp;hp.reset();hp.write(0,255);hp.write(1,0xaf);hp.write(4,0);hp.write(8,4);hp.write(9,0);hp.tick(4);
 for(unsigned i=0;i<100;++i){hp.tick(1);assert(hp.mixedAmplitude()==-15);}
 puts("PASS CP43: all 131071 long RANDOM states, channel polarity, volume override and HPF XOR");
}
