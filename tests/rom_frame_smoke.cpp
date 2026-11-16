// For user-owned local ROMs only. Never ship ROM or BIOS content in checkpoint.
#include "cipher7800/core_api.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
#include <unordered_set>
int main(int argc,char**argv){
 if(argc<2||argc>4){fprintf(stderr,"Usage: %s GAME.a78 [BIOS.rom|none] [frames]\n",argv[0]);return 2;}
 auto*c=cipher7800_create();if(!c)return 1;
 if(argc>=3&&std::string(argv[2])!="none"){
  std::ifstream f(argv[2],std::ios::binary);std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)),{});
  if(!cipher7800_load_bios_bytes(c,b.data(),b.size())){fprintf(stderr,"BIOS: %s\n",cipher7800_last_error(c));return 1;}
 }
 if(!cipher7800_load_rom(c,argv[1])){fprintf(stderr,"ROM: %s\n",cipher7800_last_error(c));cipher7800_destroy(c);return 1;}
 if(!cipher7800_mapper_supported(c)){fprintf(stderr,"UNSUPPORTED CARTRIDGE: mapper or auxiliary hardware unavailable, 0 frames advanced.\n");cipher7800_destroy(c);return 3;}
 int n=argc>=4?std::atoi(argv[3]):8;if(n<0||n>300)return 2;
 char title[128];cipher7800_rom_title(c,title,sizeof title);
 std::vector<uint32_t> frame(size_t(cipher7800_frame_width())*cipher7800_frame_height());
 for(int i=0;i<n;i++)cipher7800_step_frame(c);
 Cipher7800CpuState state{};state.struct_size=sizeof state;cipher7800_cpu_state(c,&state);
 cipher7800_copy_frame_argb(c,frame.data(),frame.size());
 std::unordered_set<uint32_t> unique(frame.begin(),frame.end());
 size_t different=0;for(auto color:frame)different+=color!=frame.front();
 printf("ROM=%s frames=%llu PC=$%04X CPU-halted=%u opcode=$%02X unique-frame-colors=%zu non-background-pixels=%zu\n",title,(unsigned long long)cipher7800_frame_count(c),state.pc,state.halted,state.illegal_opcode,unique.size(),different);
 printf("DIAGNOSTIC ONLY. Nonblack pixels or CPU activity do not establish playable compatibility.\n");
 const bool progressed=(n==0 || cipher7800_frame_count(c)==uint64_t(n));
 if(!progressed)fprintf(stderr,"BOOT FAILURE: requested %d frames, advanced %llu.\n",n,(unsigned long long)cipher7800_frame_count(c));
 cipher7800_destroy(c);return progressed?0:4;
}
