// Bounded last-instructions trace to help identify BIOS/CPU/memory failures.
// No game code, BIOS bytes or ROMs distributed with the project.
#include "cipher7800/core_api.h"
#include <deque>
#include <fstream>
#include <iterator>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){
 if(argc<2||argc>4){fprintf(stderr,"Usage: %s GAME.a78 [BIOS.rom|none] [instruction-limit]\n",argv[0]);return 2;}
 auto*c=cipher7800_create();if(!c)return 1;
 if(argc>=3&&std::string(argv[2])!="none"){
  std::ifstream f(argv[2],std::ios::binary);std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),{});
  if(!cipher7800_load_bios_bytes(c,bytes.data(),bytes.size())){fprintf(stderr,"BIOS: %s\n",cipher7800_last_error(c));return 1;}
 }
 if(!cipher7800_load_rom(c,argv[1])){fprintf(stderr,"ROM: %s\n",cipher7800_last_error(c));return 1;}
 unsigned cap=argc==4?unsigned(std::strtoul(argv[3],nullptr,10)):100000;
 if(!cap||cap>1000000){fprintf(stderr,"Limit must be 1..1000000\n");return 2;}
 std::deque<std::string> trail;unsigned steps=0;
 for(;steps<cap;steps++){
  Cipher7800CpuState s{};s.struct_size=sizeof s;cipher7800_cpu_state(c,&s);
  char line[256];std::snprintf(line,sizeof line,"#%u PC=%04X OPC=%02X A=%02X X=%02X Y=%02X SP=%02X P=%02X CYC=%llu",steps,s.pc,cipher7800_debug_read(c,s.pc),s.a,s.x,s.y,s.sp,s.status,(unsigned long long)s.cycles);
  trail.emplace_back(line);if(trail.size()>64)trail.pop_front();
  if(!cipher7800_step_instruction(c))break;
 }
 Cipher7800CpuState s{};s.struct_size=sizeof s;cipher7800_cpu_state(c,&s);
 for(const auto&line:trail)puts(line.c_str());
 printf("STOP steps=%u pc=%04X halted=%u bad=%02X\n",steps,s.pc,s.halted,s.illegal_opcode);
 cipher7800_destroy(c);
}
