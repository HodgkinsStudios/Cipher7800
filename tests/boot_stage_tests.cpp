// CP39: native boot diagnostic must reflect an actual opcode fetch after
// BIOS disable; a BIOS loop, interrupted fetch, or MARIA output is not entry.
#include "core/Emulator.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
int main(){
 Emulator emu;std::string err;
 std::vector<uint8_t> rom(32768,0xea),bios(4096,0xea);
 rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
 // Enable native mode and keep BIOS mapped, jump to $8000. A cartridge
 // address alone is not the diagnostic's definition of native entry.
 const uint8_t init[]={0xa9,2,0x85,1,0x85,1,0x4c,0,0x80};
 std::copy(std::begin(init),std::end(init),bios.begin());bios[4092]=0;bios[4093]=0xf0;
 assert(emu.loadRomMemory(rom.data(),rom.size(),"boot-stage fixture",err));
 assert(emu.loadBiosMemory(bios.data(),bios.size(),err));
 emu.stepFrame();assert(emu.bus().mariaEnabled()&&emu.bus().biosOverlay()&&emu.nativeEntryFrame()==0);
 emu.bus().write(1,7);emu.stepFrame();assert(emu.nativeEntryFrame()==2&&emu.bus().nativeEntryPc()==0x8000);
 emu.reset();assert(!emu.nativeEntryFrame()&&!emu.bus().nativeOpcodeSeen());
 emu.setBiosEnabled(false);emu.stepInstruction();assert(emu.nativeEntryFrame()==1&&emu.bus().nativeEntryPc()==0x8000);
 // PAL BIOS hands off with native MARIA and external ROM selected but
 // INPTCTRL unlocked. A real cart opcode is already native entry; the
 // lock bit may be set later (or never in a diagnostic cartridge).
 emu.setBiosEnabled(true);
 // Use a RAM-resident synthetic BIOS handoff, as on the PAL console.
 std::vector<uint8_t> boot(4096,0xea);boot[4092]=0;boot[4093]=0xf0;
 // BIOS enables MARIA, copies a five-byte handoff to $1800, jumps there.
 const uint8_t program[]={0xa9,2,0x85,1,0xa2,7,0xbd,0x20,0xf0,0x9d,0x00,0x18,0xca,0x10,0xf7,0x4c,0x00,0x18};
 std::copy(std::begin(program),std::end(program),boot.begin());
 const uint8_t handoff[]={0xa9,6,0x85,1,0x4c,0x00,0x80,0xea};
 std::copy(std::begin(handoff),std::end(handoff),boot.begin()+0x20);
 assert(emu.loadBiosMemory(boot.data(),boot.size(),err));
 emu.stepFrame();assert(emu.bus().inptctrl()==6&&!emu.bus().biosOverlay());
 assert(emu.nativeEntryFrame()==1&&emu.bus().nativeEntryPc()==0x8000);
 puts("PASS CP89 unlocked native BIOS handoff");
 puts("PASS CP39: distinguish BIOS-active cartridge fetch from native entry after BIOS disable; reset/bypass");
}
