// CP11 diagnostic-only ROM boot timeline. Does not certify playability.
// Store externally supplied BIOS/ROMs outside the project checkpoint.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
static void snapshot(Cipher7800Core* c,unsigned requested){
    const uint64_t frames=cipher7800_frame_count(c);
    Cipher7800CpuState s{};s.struct_size=sizeof s;cipher7800_cpu_state(c,&s);
    Cipher7800FrameTiming ft{};ft.struct_size=sizeof ft;cipher7800_frame_timing(c,&ft);
    std::vector<uint32_t> pixels(size_t(cipher7800_frame_width())*cipher7800_frame_height());
    cipher7800_copy_frame_argb(c,pixels.data(),pixels.size());
    const uint32_t background=pixels.front();
    std::set<uint32_t> colors(pixels.begin(),pixels.end());
    unsigned foreground=0,activeRows=0,dlRows=0;
    for(unsigned row=0;row<cipher7800_frame_height();++row){
        unsigned visible=0;
        for(unsigned x=0;x<cipher7800_frame_width();++x)
            visible+=pixels[row*cipher7800_frame_width()+x]!=background;
        foreground+=visible;
        activeRows+=visible!=0;
        Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;
        if(cipher7800_maria_line_trace(c,row,&t))dlRows+=t.headers!=0;
    }
    // FNV1a checksum is useful for detecting frame differences across revisions.
    uint32_t hash=2166136261u;
    for(uint32_t pixel:pixels){hash^=pixel;hash*=16777619u;}
    std::printf("%u,%llu,%04X,%u,%02X,%llu,%u,%u,%u,%zu,%08X,%llu,%llu,%llu,%llu\n",
       requested,(unsigned long long)frames,s.pc,unsigned(s.halted),unsigned(s.illegal_opcode),
       (unsigned long long)s.cycles,activeRows,dlRows,foreground,colors.size(),hash,
       (unsigned long long)ft.cpu_cycles,(unsigned long long)ft.maria_stolen_slots,
       (unsigned long long)ft.dli_requests,(unsigned long long)ft.wsync_stalls);
}
int main(int argc,char** argv){
    if(argc<2||argc>5){std::fprintf(stderr,"Usage: %s ROM.a78 [BIOS.rom|none] [frames, default 300 max 10000] [fixed-bank6]\n",argv[0]);return 2;}
    const unsigned target=argc>=4?unsigned(std::strtoul(argv[3],nullptr,10)):300u;
    if(target<1||target>10000)return 2;
    auto*c=cipher7800_create();if(!c)return 1;
    if(argc==5){
        if(std::string(argv[4])!="fixed-bank6"){
            std::fprintf(stderr,"Unknown cartridge option: %s\n",argv[4]);cipher7800_destroy(c);return 2;
        }
        cipher7800_set_fixed_bank6_override(c,1);
    }
    if(argc>=3&&std::string(argv[2])!="none"&&!cipher7800_load_bios(c,argv[2])){
       std::fprintf(stderr,"BIOS failure: %s\n",cipher7800_last_error(c));cipher7800_destroy(c);return 2;
    }
    if(!cipher7800_load_rom(c,argv[1])){
       std::fprintf(stderr,"ROM failure: %s\n",cipher7800_last_error(c));cipher7800_destroy(c);return 2;
    }
    if(!cipher7800_mapper_supported(c)){
       std::fprintf(stderr,"UNSUPPORTED: cartridge mapper or declared extra hardware is not emulated. 0 frames processed.\n");
       cipher7800_destroy(c);return 3;
    }
    std::puts("requested,frames,pc,halted,bad_opcode,cycles,visible_rows,rows_with_dl_headers,pixels_different_from_top_left,distinct_argb,frame_fnv1a,cpu_cycles_last_frame,dma_stolen_slots_last_frame,dli_requests_last_frame,wsync_stalls_last_frame");
    for(unsigned i=1;i<=target;++i){
       cipher7800_step_frame(c);
       if(i==1||i==30||i==120||i==300||i==target)snapshot(c,i);
       if(cipher7800_frame_count(c)!=i){
          snapshot(c,i); // keep the failure state's CPU PC / last frame data
          std::fprintf(stderr,"HALTED_OR_NO_ADVANCE at requested frame %u, actual %llu\n",i,(unsigned long long)cipher7800_frame_count(c));
          cipher7800_destroy(c);return 4;
       }
    }
    cipher7800_destroy(c);return 0;
}
