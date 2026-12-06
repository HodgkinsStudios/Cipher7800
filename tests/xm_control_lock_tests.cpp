// CP90: late XM CNTRL5 peripheral lock behavior, no external ROM required.
#include "core/Emulator.hpp"
#include <array>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 Emulator e;std::string error;std::vector<uint8_t> cart(49152,0xea);
 cart[0x8000]=0x4c;cart[0x8001]=0;cart[0x8002]=0xc0;cart[0xbffc]=0;cart[0xbffd]=0xc0;
 e.setBiosEnabled(false);e.setExpansionPolicy(3);assert(e.loadRomMemory(cart.data(),cart.size(),"XM lock fixture",error));
 std::array<uint8_t,4096> hsc{};hsc[0]=0x5a;assert(e.loadHscMemory(hsc.data(),hsc.size(),error));auto& b=e.bus();auto& x=b.expansion();
 unsigned cases=0;
 // Test all initial combinations, with either lock alone or both.
 for(unsigned initial=0;initial<4;++initial)for(unsigned lock=0;lock<4;++lock){
   e.reset();const uint8_t start=4|(initial&1?8:0)|(initial&2?16:0);
   b.write(0x470,start);b.write(0x472,(lock&1?16:0)|(lock&2?8:0));
   bool hs=initial&1,pk=initial&2;
   for(unsigned requested: {0u,3u,0u,1u,2u,3u,0u}){
     // Attempt to clear the lock bits; unrelated RAM controls remain writable.
     b.write(0x472,0);b.write(0x470,4|(requested&1?8:0)|(requested&2?16:0)|0x20);
     hs=(requested&1)||((lock&1)&&hs);if(!(lock&2))pk=requested&2;
     assert(x.hscEnabled()==hs&&x.pokeyMapped(0x450)==pk);
     assert((b.read(0x3000)==0x5a)==hs&&(b.dmaRead(0x3000)==0x5a)==hs);
     assert(x.ramMapped(0x4000));b.write(0x4000,0x31);assert(b.read(0x4000)==0x31);
     ++cases;
   }
 }
 // Locked HSC persists across disable attempts, but not across reset;
 // the attached battery SRAM itself must survive reset.
 e.reset();b.write(0x470,0x0c);b.write(0x1000,0x77);b.write(0x472,0x10);b.write(0x470,4);
 assert(b.read(0x1000)==0x77&&b.dmaRead(0x1000)==0x77);b.write(0x1000,0x88);e.reset();assert(!x.hscEnabled()&&b.read(0x3000)!=0x5a);
 b.write(0x470,0x0c);assert(b.read(0x1000)==0x88);b.write(0x470,4);assert(!x.hscEnabled());
 // XBoard must not acquire XM-only locks.
 e.setExpansionPolicy(2);b.write(0x472,0x10);assert(x.pokeyMapped(0x450));b.write(0x470,0);assert(!x.pokeyMapped(0x450)&&x.hscEnabled());
 printf("PASS CP90 XM: %u control-transition cases, CPU/MARIA HSC routing, SRAM persistence, reset release and XBoard isolation\n",cases);
}
