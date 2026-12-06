// CP91: legacy A78 headers can claim both a full 48 KiB linear ROM and
// a read-decoded cartridge POKEY at $4000, while requesting an XM board.
// Verify narrowly guarded legacy mapping, no changes to the original bytes,
// strict/modern metadata, or hardware control of the expansion POKEY.
#include "core/Emulator.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace cipher7800;
static std::vector<uint8_t> fixture(){
 std::vector<uint8_t> a(128+0xc000,0xea);std::fill(a.begin(),a.begin()+128,0);a[0]=1;
 const char* magic="ATARI7800";std::copy(magic,magic+9,a.begin()+1);a[51]=0xc0;a[54]=1;a[63]=1;
 for(unsigned i=0;i<0x4000;++i)a[128+i]=uint8_t((i*3u)^0x71u);
 a[128+0x4000]=0x78; // reset $8000, NMI $8100, IRQ $8200
 a[a.size()-8]=0xff;a[a.size()-7]=0x47;
 a[a.size()-6]=0;a[a.size()-5]=0x81;a[a.size()-4]=0;a[a.size()-3]=0x80;a[a.size()-2]=0;a[a.size()-1]=0x82;
 return a;
}
static void load(Emulator&e,const std::vector<uint8_t>&a){std::string err;assert(e.loadRomMemory(a.data(),a.size(),"legacy XM fixture",err)&&e.running());assert(e.cartridge().bytes().size()==a.size()-128&&std::equal(a.begin()+128,a.end(),e.cartridge().bytes().begin()));}
int main(){Emulator e;e.setBiosEnabled(false);auto a=fixture();load(e,a);assert(e.expansionType()==3);
 // All 16 KiB of CPU and MARIA read window must be ROM, not POKEY mirrors.
 for(unsigned i=0;i<0x4000;++i){assert(e.bus().read(0x4000+i)==a[128+i]);assert(e.bus().dmaRead(0x4000+i)==a[128+i]);}
 assert(!e.cartridge().pokeyAt(0x4000));assert(!e.cartridge().pokeyAt(0x450));assert(!e.bus().expansion().pokeyMapped(0x450));
 e.bus().write(0x470,0x10);assert(e.bus().expansion().pokeyMapped(0x450));e.bus().write(0x45f,3);assert(e.bus().read(0x4000)==a[128]);
 e.bus().write(0x470,0);assert(!e.bus().expansion().pokeyMapped(0x450));
 // Strict policy and manual fixed-bank policy remain header-driven.
 for(unsigned policy:{0u,1u}){e.setBank6Policy(policy);assert(e.cartridge().pokeyAt(0x4000));}e.setBank6Policy(2);
 // Modern descriptors, no XM, wrong geometry/footer, erased lower window,
 // and invalid vectors do not trigger the new inference.
 for(unsigned kind=0;kind<6;++kind){auto b=a;switch(kind){
 case 0:b[0]=4;b[64]=0;b[65]=0;b[66]=0;b[67]=5;break;
 case 1:b[63]=0;break;
 case 2:b[52]=1;break;
 case 3:b[b.size()-7]=0x87;break;
 case 4:std::fill(b.begin()+128,b.begin()+128+0x4000,0xff);break;
 case 5:b[b.size()-5]=0;break;
 }load(e,b);assert(e.cartridge().pokeyAt(0x4000));}
 puts("PASS CP91: 32768 mapped CPU/MARIA bytes, XM gate, strict/modern and six structural guards");}
