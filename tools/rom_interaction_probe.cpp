// CP12 reproducible virtual-controller behavioral probe (not playability certification).
// Compares idle and scripted gamepads from the same reset state. No ROM data embedded.
#include "cipher7800/core_api.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_set>
static unsigned foregroundPixels(const std::vector<uint32_t>& frame){
  const uint32_t background=frame.front();
  unsigned foreground=0;
  for(uint32_t p:frame)foreground+=(p!=background);
  return foreground;
}
static uint32_t hashFrame(Cipher7800Core* core,std::vector<uint32_t>& frame){
  cipher7800_copy_frame_argb(core,frame.data(),frame.size());
  uint32_t h=2166136261u;for(uint32_t p:frame){h^=p;h*=16777619u;}return h;
}
int main(int argc,char** argv){
  if(argc<2||argc>5){std::fprintf(stderr,"Usage: %s GAME.a78 [BIOS.rom|none] [frames 400..2000] [fixed-bank6]\n",argv[0]);return 2;}
  const unsigned limit=argc>=4?unsigned(std::strtoul(argv[3],nullptr,10)):600u;
  if(limit<400||limit>2000)return 2;
  if(argc==5&&std::strcmp(argv[4],"fixed-bank6")!=0)return 2;
  Cipher7800Core *idle=cipher7800_create(),*action=cipher7800_create();
  if(!idle||!action)return 1;
  for(Cipher7800Core* c:{idle,action}){
    if(argc==5)cipher7800_set_fixed_bank6_override(c,1);
    if(argc>=3&&std::strcmp(argv[2],"none")!=0&&!cipher7800_load_bios(c,argv[2]))return 2;
    if(!cipher7800_load_rom(c,argv[1])||!cipher7800_mapper_supported(c)){
      std::fprintf(stderr,"Unsupported or missing ROM: %s\n",cipher7800_last_error(c));return 3;
    }
  }
  std::vector<uint32_t> p(size_t(cipher7800_frame_width())*cipher7800_frame_height());
  unsigned differences=0,changedIdle=0,changedAction=0;
  unsigned finalIdleForeground=0,finalActionForeground=0;
  uint32_t lastIdle=0,lastAction=0;
  std::unordered_set<uint32_t> uniqueIdle,uniqueAction;
  for(unsigned f=0;f<limit;++f){
    uint16_t keys=0;
    // Reset/Select/Fire pulses, then movement+fire. No game-specific behavior.
    if(f>=180&&f<186)keys=uint16_t(1u<<12); // console Reset
    if(f>=215&&f<221)keys=uint16_t(1u<<13); // Select
    if(f>=250&&f<285)keys=uint16_t(1u<<4);  // P0 Fire 1
    if(f>=320&&f<410)keys=uint16_t((1u<<3)|(1u<<4)); // P0 Right + Fire
    cipher7800_set_inputs(action,keys);
    cipher7800_step_frame(idle);cipher7800_step_frame(action);
    if(cipher7800_frame_count(idle)!=f+1||cipher7800_frame_count(action)!=f+1){
      std::printf("HALTED at requested %u idle=%llu action=%llu\n",f+1,
         (unsigned long long)cipher7800_frame_count(idle),(unsigned long long)cipher7800_frame_count(action));return 4;
    }
    uint32_t i=hashFrame(idle,p);
    finalIdleForeground=foregroundPixels(p);
    uint32_t a=hashFrame(action,p);
    finalActionForeground=foregroundPixels(p);
    differences+=i!=a;changedIdle+=(f>0&&i!=lastIdle);changedAction+=(f>0&&a!=lastAction);
    lastIdle=i;lastAction=a;uniqueIdle.insert(i);uniqueAction.insert(a);
  }
  std::printf("frames=%u different_frames=%u idle_hashes=%zu action_hashes=%zu idle_changes=%u action_changes=%u final_idle=%08X final_action=%08X idle_foreground=%u action_foreground=%u\n",
    limit,differences,uniqueIdle.size(),uniqueAction.size(),changedIdle,changedAction,lastIdle,lastAction,finalIdleForeground,finalActionForeground);
  cipher7800_destroy(idle);cipher7800_destroy(action);
}
