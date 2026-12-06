// CP109: an actual native opcode fetch is historical evidence, not proof
// that the cartridge stays in native mode. Synthetic data only.
#include "core/Emulator.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 for(bool locked:{false,true})for(unsigned addr:{0x01u,0x05u,0x101u,0x201u,0x301u}){
  Emulator emu;std::string err;
  std::vector<uint8_t> rom(32768,0xea),bios(4096,0xea);
  const uint8_t cart[]={0xa9,0,0x8d,uint8_t(addr),uint8_t(addr>>8),0x4c,5,0x80};
  std::copy(std::begin(cart),std::end(cart),rom.begin());rom[32764]=0;rom[32765]=0x80;
  const uint8_t init[]={0xa9,2,0x85,1,0xa2,7,0xbd,0x20,0xf0,0x9d,0x00,0x18,0xca,0x10,0xf7,0x4c,0x00,0x18};
  const uint8_t handoff[]={0xa9,uint8_t(locked?7:6),0x85,1,0x4c,0x00,0x80,0xea};
  std::copy(std::begin(init),std::end(init),bios.begin());std::copy(std::begin(handoff),std::end(handoff),bios.begin()+0x20);bios[4092]=0;bios[4093]=0xf0;
  assert(emu.loadRomMemory(rom.data(),rom.size(),"synthetic handoff",err));
  assert(emu.loadBiosMemory(bios.data(),bios.size(),err));
  for(unsigned i=0;i<100 && emu.cpu().pc!=0x8000;++i)assert(emu.stepInstruction());
  assert(emu.cpu().pc==0x8000);assert(!emu.bus().nativeOpcodeSeen());assert(emu.bus().inptctrl()==(locked?7:6));
  assert(emu.stepInstruction());assert(emu.bus().nativeOpcodeSeen());assert(emu.bus().nativeEntryPc()==0x8000);assert(emu.nativeEntryFrame()==1);
  assert(emu.stepInstruction());assert(emu.bus().inptctrl()==(locked?7:0));assert(emu.bus().mariaEnabled()==locked);assert(emu.bus().biosOverlay()!=locked);
  // Historical entry persists even after losing native mode, while current
  // control bits show that we cannot certify sustained native execution.
  assert(emu.bus().nativeOpcodeSeen()&&emu.nativeEntryFrame()==1);
  emu.reset();assert(!emu.bus().nativeOpcodeSeen()&&emu.nativeEntryFrame()==0);
 }
 puts("PASS CP109: 10 synthetic unlocked/locked native handoff and mode-loss checks");
}
