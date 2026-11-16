// Standalone diagnostics. Use ROM and BIOS supplied separately by the user.
// Does not embed or redistribute cartridge or BIOS bytes.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
int main(int argc,char**argv){
    if(argc!=5){
        std::cerr<<"Usage: maria_trace_dump GAME.a78 BIOS.rom|none FRAMES output.csv\n"
                 <<"Writes per-scanline MARIA activity for the final emulated frame.\n";
        return 2;
    }
    char* end=nullptr;
    const long frames=std::strtol(argv[3],&end,10);
    if(end==argv[3]||*end||frames<1||frames>10000){std::cerr<<"Frames must be 1..10000\n";return 2;}
    Cipher7800Core* c=cipher7800_create();
    if(!c){std::cerr<<"Core creation failed\n";return 1;}
    struct Destroy { Cipher7800Core* core;~Destroy(){cipher7800_destroy(core);} } cleanup{c};
    if(std::string(argv[2])!="none"&&!cipher7800_load_bios(c,argv[2])){
        std::cerr<<"BIOS: "<<cipher7800_last_error(c)<<"\n";return 1;
    }
    if(!cipher7800_load_rom(c,argv[1])){
        std::cerr<<"ROM: "<<cipher7800_last_error(c)<<"\n";return 1;
    }
    if(!cipher7800_mapper_supported(c)){
        std::cerr<<"Unsupported cartridge mapper; no trace available\n";return 1;
    }
    for(long i=0;i<frames;++i)cipher7800_step_frame(c);
    std::vector<uint32_t> pixels(size_t(cipher7800_frame_width())*cipher7800_frame_height());
    if(!cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()))return 1;
    std::ofstream csv(argv[4]);
    if(!csv){std::cerr<<"Unable to open output CSV\n";return 1;}
    csv<<"row,raster,dma_enabled,ctrl,zone_flags,zone_offset,display_list,character_map,headers,direct_bytes,character_map_reads,character_graphics_reads,occupied_pixels,nonblack_pixels,distinct_rgb_colors,dma_clocks,dll_entry_address,display_list_end,new_zone,stop_reason,zero_graphics_bytes,nonzero_graphics_bytes,hole_graphics_bytes\n";
    const unsigned w=cipher7800_frame_width();
    unsigned totalActive=0,totalNonblack=0;
    for(unsigned row=0;row<cipher7800_frame_height();++row){
        Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;
        if(!cipher7800_maria_line_trace(c,row,&t))return 1;
        Cipher7800MariaLineDetail d{};d.struct_size=sizeof d;
        if(!cipher7800_maria_line_detail(c,row,&d))return 1;
        auto first=pixels.begin()+size_t(row)*w;
        unsigned nonblack=0,distinct=0;
        std::vector<uint32_t> colors(first,first+w);
        std::sort(colors.begin(),colors.end());
        distinct=unsigned(std::unique(colors.begin(),colors.end())-colors.begin());
        for(unsigned x=0;x<w;++x)nonblack+=(first[x]&0x00ffffffu)!=0;
        totalActive+=t.occupied_pixels;totalNonblack+=nonblack;
        csv<<row<<','<<t.raster<<','<<unsigned(t.dma_enabled)<<','<<unsigned(t.ctrl)<<','
           <<unsigned(t.zone_flags)<<','<<unsigned(t.zone_offset)<<','
           <<t.display_list<<','<<t.character_map<<','<<t.headers<<','
           <<t.direct_bytes<<','<<t.character_map_reads<<','<<t.character_graphics_reads<<','
           <<t.occupied_pixels<<','<<nonblack<<','<<distinct<<','<<t.dma_clocks<<','
           <<d.dll_entry_address<<','<<d.display_list_end<<','<<unsigned(d.new_zone)<<','
           <<unsigned(d.stop_reason)<<','<<d.zero_graphics_bytes<<','
           <<d.nonzero_graphics_bytes<<','<<d.hole_graphics_bytes<<'\n';
    }
    Cipher7800CpuState s{};s.struct_size=sizeof s;
    cipher7800_cpu_state(c,&s);
    std::cout<<"Frames="<<frames<<" CPU_PC=$"<<std::hex<<s.pc<<std::dec
             <<" halted="<<unsigned(s.halted)<<" occupied="<<totalActive
             <<" nonblack="<<totalNonblack<<" CSV="<<argv[4]<<"\n"
             <<"Diagnostic only: pixels/CPU progress are not playable-game certification.\n";
    return csv?0:1;
}
