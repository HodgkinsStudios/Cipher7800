// CP87: separate physical DMA chronology from the host viewport. The timing
// model's raster-level predictions are independently exercised through SALLY.
#include "core/Emulator.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
static void boot(Emulator& e,const std::vector<uint8_t>& code,bool pal,bool nmi=false){
 std::vector<uint8_t> rom(32768,0xea);std::copy(code.begin(),code.end(),rom.begin());
 rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 if(nmi){const uint8_t handler[]={0x85,0x24,0x85,0x24,0x85,0x24,0xa5,0x28,0x8d,0x00,0x18,0xee,0x01,0x18,0x40};std::copy(std::begin(handler),std::end(handler),rom.begin()+0x1000);rom[0x7ffa]=0;rom[0x7ffb]=0x90;}
 std::string err;e.setRegionPolicy(pal?2:1);assert(e.loadRomMemory(rom.data(),rom.size(),"CP87 timing fixture",err));
}
static void mstat(bool pal){
 Emulator e;const unsigned total=pal?313:263,end=pal?308:258;std::vector<uint8_t> code;
 for(unsigned i=0;i<total;++i){unsigned a=0x1800+i;code.insert(code.end(),{0xa5,0x28,0x8d,uint8_t(a),uint8_t(a>>8),0x85,0x24});}
 auto loop=uint16_t(0x8000+code.size());code.insert(code.end(),{0x4c,uint8_t(loop),uint8_t(loop>>8)});boot(e,code,pal);e.stepFrame();
 for(unsigned i=0;i<total;++i){unsigned observed=e.bus().read(0x1800+i)&0x80;unsigned expected=(i<16||i>=end)?0x80:0;if(observed!=expected)std::printf("MSTAT raster %u got %u wanted %u\n",i,observed,expected);assert(observed==expected);}
 std::printf("%s MSTAT: %u active, %u blank; sampled through CPU each raster\n",pal?"PAL":"NTSC",end-16,total-(end-16));
}
static void dli(bool pal){
 Emulator e;boot(e,{0x4c,0,0x80},pal,true);auto& b=e.bus();b.write(0x2c,0x19);b.write(0x30,0);b.write(0x3c,0x40);b.write(0x1800,0);b.write(0x1801,0);
 unsigned rows=pal?290:240,z=0;while(rows){unsigned n=std::min(rows,16u);b.write(0x1900+3*z,n-1);b.write(0x1901+3*z,0x1b);b.write(0x1902+3*z,0);++z;rows-=n;}
 b.write(0x1900+3*z,0x8f);b.write(0x1901+3*z,0x1b);b.write(0x1902+3*z,0);b.write(0x1b00,0);b.write(0x1b01,0);
 e.stepFrame();assert(!e.cpu().halted);assert(b.read(0x1801)==1);assert((b.read(0x1800)&0x80)!=0);assert(e.frameTiming().dliRequests==1);
 std::printf("%s final-zone DLI: 3 WSYNCs then MSTAT=$%02x, exactly one NMI\n",pal?"PAL":"NTSC",b.read(0x1800));
}
int main(){for(bool pal:{false,true}){mstat(pal);dli(pal);}puts("PASS CP87 MSTAT raster interval and terminal DLI / WSYNC interaction");}
