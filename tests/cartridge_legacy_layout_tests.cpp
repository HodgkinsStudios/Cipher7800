// Synthetic legacy container layouts, no commercial ROM bytes.
#include "core/Cartridge.hpp"
#include <cassert>
#include <algorithm>
#include <cstdio>
using namespace cipher7800;
static std::vector<uint8_t> image(unsigned n,unsigned type){
 std::vector<uint8_t> a(128+n*0x4000u);a[0]=1;const char* magic="ATARI7800";std::copy(magic,magic+9,a.begin()+1);
 unsigned size=n*0x4000u;a[49]=size>>24;a[50]=size>>16;a[51]=size>>8;a[52]=size;a[53]=type>>8;a[54]=type;
 for(unsigned i=0;i<n;i++)std::fill_n(a.begin()+128+i*0x4000u,0x4000u,uint8_t(0x40+i));
 return a;
}
static void footer(std::vector<uint8_t>& a,size_t end){a[end-7]=0xf7;a[end-4]=0x10;a[end-3]=0xc0;a[end-6]=0x20;a[end-5]=0xc0;a[end-2]=0x30;a[end-1]=0xc0;a[end-0x4000+0x10]=0xea;}
static void load(Cartridge& c,const std::vector<uint8_t>& a){std::string err;assert(c.loadMemory(a.data(),a.size(),"synthetic",err));assert(c.bytes().size()==a.size()-128);assert(std::equal(c.bytes().begin(),c.bytes().end(),a.begin()+128));}
int main(){
 Cartridge c;auto a=image(9,0x0a);footer(a,a.size());std::fill(a.begin()+128+0x4000-8,a.begin()+128+0x4000,0);
 load(c,a);assert(c.supportedMapper()&&!c.info().legacyExtraRomLast);assert(c.read(0x4000)==0x40&&c.read(0xc000)==0x48);
 auto b=a;std::rotate(b.begin()+128,b.begin()+128+0x4000,b.end());load(c,b);assert(c.supportedMapper()&&c.info().legacyExtraRomLast);
 for(unsigned bank=0;bank<32;bank++){c.write(0x8000,bank);for(unsigned offset=0;offset<0x4000;offset++){
  assert(c.read(0x4000+offset)==a[128+offset]);assert(c.read(0x8000+offset)==a[128+((bank%8)+1)*0x4000+offset]);assert(c.read(0xc000+offset)==a[128+8*0x4000+offset]);
  assert(c.read(0x8000+offset,true)==c.read(0x8000+offset));}}
 c.setBank6Policy(0);assert(c.read(0x4000)==0x41&&c.read(0xc000)==0x40);c.setBank6Policy(1);assert(c.read(0xc000)==0x40);c.setBank6Policy(2);
 auto bad=b;bad.back()=1;load(c,bad);assert(!c.info().legacyExtraRomLast);bad=b;bad[128+0x20000-7]=0;load(c,bad);assert(!c.info().legacyExtraRomLast);bad=b;bad[0]=4;bad[64]=1;bad[65]=4;load(c,bad);assert(!c.info().legacyExtraRomLast);bad=b;bad[52]=1;load(c,bad);assert(!c.info().legacyExtraRomLast);
 auto linear=image(3,0);footer(linear,linear.size());auto over=linear;over.insert(over.end(),{0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88});load(c,over);assert(c.supportedMapper()&&c.info().legacyLinearTrailingEight);for(unsigned addr=0x4000;addr<0x10000;addr++)assert(c.read(addr)==linear[128+addr-0x4000]);
 c.setBank6Policy(0);assert(!c.supportedMapper());c.setBank6Policy(1);assert(!c.supportedMapper());c.setBank6Policy(2);
 bad=over;bad[linear.size()-7]=0;load(c,bad);assert(!c.supportedMapper());bad=over;bad[0]=4;load(c,bad);assert(!c.supportedMapper());bad=over;bad[52]=8;load(c,bad);assert(!c.supportedMapper());
 std::puts("PASS CP84: EXROM alternate ordering, all 32 bank writes and CPU/DMA reads, bounded linear trailer and strict/modern guards");
}
