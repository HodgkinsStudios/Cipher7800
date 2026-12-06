// Native developer diagnostic, intentionally not part of the public C ABI.
// Opcode fetch after locked native mode and BIOS disable is evidence of cartridge
// entry, NOT evidence of a correct title screen or game playability.
#include "core/Emulator.hpp"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>
using namespace cipher7800;
int main(int argc,char**argv){
 if(argc!=4&&argc!=5){std::cerr<<"usage: rom_boot_stage ROM BIOS-or-dash FRAMES [auto|ntsc|pal]\n";return 2;}
 Emulator emu;std::string error;
 if(argc==5){const std::string mode=argv[4];if(mode=="pal")emu.setRegionPolicy(2);else if(mode=="ntsc")emu.setRegionPolicy(1);else if(mode!="auto"){std::cerr<<"invalid console timing\n";return 2;}}
 if(std::string(argv[2])!="-"){
  std::ifstream f(argv[2],std::ios::binary);std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f),{}};
  if(!emu.loadBiosMemory(bytes.data(),bytes.size(),error)){std::cerr<<error<<'\n';return 2;}
 }else emu.setBiosEnabled(false);
 if(!emu.loadRom(argv[1],error)){std::cerr<<error<<'\n';return 2;}
 if(!emu.running()){std::cerr<<"unsupported cartridge configuration\n";return 3;}
 unsigned frames=std::strtoul(argv[3],nullptr,10);
 for(unsigned i=0;i<frames&&!emu.cpu().halted;++i)emu.stepFrame();
 std::set<uint32_t> colors(emu.framebuffer().begin(),emu.framebuffer().end());
 std::cout<<emu.timing().frames<<','<<emu.nativeEntryFrame()<<','<<std::hex<<emu.bus().nativeEntryPc()<<','<<emu.cpu().pc<<','<<unsigned(emu.bus().inptctrl())<<','<<std::dec<<emu.bus().biosOverlay()<<','<<emu.bus().mariaEnabled()<<','<<emu.cpu().halted<<','<<std::hex<<unsigned(emu.cpu().illegalOpcode)<<','<<std::dec<<colors.size()<<'\n';
 return emu.cpu().halted?4:0;
}
