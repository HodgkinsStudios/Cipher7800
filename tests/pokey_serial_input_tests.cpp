#include "core/Pokey.hpp"
#include <iostream>
#include <cstdint>
using cipher7800::Pokey;
unsigned total=0, failed=0;
void check(bool ok,const char* label){++total;if(!ok){if(failed<15)std::cerr<<label<<" at check "<<total<<'\n';++failed;}}
void pin(Pokey& p,bool high){
#ifndef CP105_PARENT
 p.setSerialInputPin(high);
#else
 (void)p;(void)high;
#endif
}
void clk(Pokey& p,bool high){
#ifndef CP105_PARENT
 p.setSerialClockPin(high);
#else
 (void)p;(void)high;
#endif
}
bool bitval(unsigned b,unsigned data,bool stop=true){return b==0?false:b==9?stop:bool(data&(1u<<(b-1)));}
void ackTimer(Pokey& p){p.write(14,0x20);p.write(14,0x24);}
void external(Pokey& p,unsigned data,bool stop=true){for(unsigned b=0;b<10;++b){pin(p,bitval(b,data,stop));clk(p,false);clk(p,true);}}
int main(){
 for(unsigned mode:{1u,3u,5u,7u})for(unsigned div:{0u,4u})for(unsigned data=0;data<256;++data){
  Pokey p;p.reset();p.write(8,0x28);p.write(4,div);p.write(6,0);p.write(15,(mode<<4)|3);p.write(14,0x24);
  unsigned period=div+7;p.tick(1000);check((p.read(14)&4)!=0,"async idle timer");
  for(unsigned b=0;b<10;++b){
   bool high=bitval(b,data);pin(p,high);check(bool(p.read(15)&0x10)==high,"raw input pin");
   p.tick(period-1);check(bool(p.read(14)&4),"async early timer");p.tick(1);check(!(p.read(14)&4),"async exact timer");
   check(bool(p.read(15)&2)==(b==9),"async busy");check(p.read(13)==(b==9?data:255),"async holding byte");
   check(bool(p.read(14)&0x20)==(b!=9),"async ready IRQ");ackTimer(p);p.tick(period);
   check(bool(p.read(14)&4)==(b==9),"async intersample/stop timer");ackTimer(p);
  }
  p.tick(1000);check((p.read(14)&4)&&!(p.read(14)&0x20),"async freeze after stop");check((p.read(15)&0xa0)==0xa0,"async error free");
 }
 for(unsigned mode:{0u,4u})for(unsigned data=0;data<256;++data){
  Pokey p;p.reset();p.write(15,(mode<<4)|3);p.write(14,0x20);
  for(unsigned b=0;b<10;++b){pin(p,bitval(b,data));clk(p,false);check(bool(p.read(15)&2)==(b==9),"external busy");check(p.read(13)==(b==9?data:255),"external holding byte");check(bool(p.read(14)&0x20)==(b!=9),"external ready");clk(p,true);}
 }
 for(unsigned mode:{2u,6u})for(unsigned div:{0u,4u})for(unsigned data=0;data<256;++data){
  Pokey p;p.reset();p.write(8,0x28);p.write(4,div);p.write(15,(mode<<4)|3);p.write(14,0x20);p.write(9,0);p.tick(4);unsigned period=div+7;
  for(unsigned b=0;b<10;++b){pin(p,bitval(b,data));p.tick(2*period-1);check(bool(p.read(15)&2)==(b==0),"internal busy before falling");p.tick(1);check(bool(p.read(15)&2)==(b==9),"internal busy after falling");check(p.read(13)==(b==9?data:255),"internal holding byte");check(bool(p.read(14)&0x20)==(b!=9),"internal ready");}
 }
 Pokey p;p.reset();p.write(14,0x20);external(p,0x34);check(p.read(13)==0x34&&!(p.read(14)&0x20)&&p.irqActive(),"ready latch");check(p.read(13)==0x34&&!(p.read(14)&0x20),"SERIN read nonack");external(p,0xb7,false);check(p.read(13)==0xb7&&!(p.read(15)&0x80)&&!(p.read(15)&0x20),"overrun and framing");p.write(10,0);check((p.read(15)&0xa0)==0xa0&&p.read(13)==0xb7&&!(p.read(14)&0x20),"SKRES only errors");p.write(14,0);check((p.read(14)&0x20)&&!p.irqActive(),"IRQEN ack");p.write(14,0x20);external(p,0x75);check(p.read(13)==0x75&&(p.read(15)&0xa0)==0xa0,"no overrun after ack");p.write(14,0);external(p,0x43);external(p,0x12);check(p.read(13)==0x12&&(p.read(15)&0xa0)==0xa0&&(p.read(14)&0x20),"masked ready no overrun");pin(p,false);clk(p,false);check(!(p.read(15)&2),"in flight");p.write(15,0);check((p.read(15)&2)&&p.read(13)==0x12&&!(p.read(15)&0x10),"init abort retains byte and raw input");clk(p,true);external(p,0x55);check(p.read(13)==0x12,"init ignores clock");
 p.reset();p.write(8,0x28);p.write(15,0x13);p.write(14,0x24);pin(p,false);p.tick(3);pin(p,true);p.tick(4);check((p.read(15)&2)&&p.read(13)==255&&(p.read(14)&0x20)&&!(p.read(14)&4),"false start sample");ackTimer(p);p.tick(100);check(p.read(14)&4,"false start freezes pair");
 p.reset();p.write(14,0x30);p.write(13,0xa5);clk(p,false);clk(p,true);check(!p.serialDataBit()&&!(p.read(14)&0x10),"external transmit rising");for(unsigned b=0;b<8;++b){clk(p,false);clk(p,true);check(p.serialDataBit()==bool((0xa5>>b)&1),"external transmit data");}clk(p,false);clk(p,true);check(p.serialDataBit(),"external transmit stop");clk(p,false);clk(p,true);check(!(p.read(14)&8),"external complete");
 // Consecutive async frames, bad stop, and IRQ acknowledgement between
 // complete frames. No STIMER between frames; each start edge releases pair 3/4.
 for(unsigned mode:{1u,3u,5u,7u}){
  p.reset();p.write(8,0x28);p.write(15,(mode<<4)|3);p.write(14,0x20);
  for(unsigned i=0;i<4;++i){unsigned data=0x11u*i+0x42u;bool stop=i!=1;
   for(unsigned b=0;b<10;++b){pin(p,bitval(b,data,stop));p.tick(14);}
   check(p.read(13)==data&&!(p.read(14)&0x20)&&(p.read(15)&2),"consecutive async frame");
   check(bool(p.read(15)&0x80)==(i==0||i==3),"framing error stays latched");
   check(bool(p.read(15)&0x20)==(i==0||i==3),"overrun stays latched");
   pin(p,true);if(i==2){p.write(10,0);p.write(14,0);p.write(14,0x20);}
  }
 }
 // Mode 1 shares async reception with an independently driven output clock.
 p.reset();p.write(15,0x13);p.write(14,0x10);p.write(13,0x96);clk(p,false);clk(p,true);check(!p.serialDataBit(),"mode1 external TX start");
 for(unsigned b=0;b<8;++b){clk(p,false);clk(p,true);check(p.serialDataBit()==bool((0x96>>b)&1),"mode1 external TX data");}
 clk(p,false);clk(p,true);check(p.serialDataBit(),"mode1 external TX stop");clk(p,false);clk(p,true);check(!(p.read(14)&8),"mode1 external TX complete");
 std::cout<<"POKEY serial receive checks: "<<(total-failed)<<"/"<<total<<" pass; "<<failed<<" failed\n";return failed?1:0;
}
