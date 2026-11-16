// Cipher7800 CP08: export approximate frame-level CPU/DMA/interrupt accounting.
// Uses only the portable public C ABI. Does not require X11, SDL or ALSA.
#include "cipher7800/core_api.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
int main(int argc,char**argv){
    if(argc!=5){std::fprintf(stderr,"Usage: %s ROM.a78 BIOS.rom|none NUM_FRAMES output.csv\n",argv[0]);return 2;}
    const long frames=std::strtol(argv[3],nullptr,10);
    if(frames<1||frames>10000){std::fprintf(stderr,"Frames must be 1..10000\n");return 2;}
    Cipher7800Core* c=cipher7800_create();
    if(!c)return 1;
    int rc=1;
    do{
        if(std::string(argv[2])!="none"){
            std::ifstream bios(argv[2],std::ios::binary);
            std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(bios)),{});
            if(!cipher7800_load_bios_bytes(c,bytes.data(),bytes.size())){
                std::fprintf(stderr,"BIOS: %s\n",cipher7800_last_error(c));break;
            }
        }
        if(!cipher7800_load_rom(c,argv[1])){std::fprintf(stderr,"ROM: %s\n",cipher7800_last_error(c));break;}
        std::ofstream output(argv[4]);
        if(!output){std::perror("CSV output");break;}
        output<<"frame,rasters,cpu_cycles,cpu_steps,cpu_available_slots,maria_stolen_slots,wsync_stalls,dli_requests,riot_irq_entries,halted,pc\n";
        for(long i=0;i<frames;i++){
            cipher7800_step_frame(c);
            Cipher7800FrameTiming t{};t.struct_size=sizeof t;
            Cipher7800CpuState cpu{};cpu.struct_size=sizeof cpu;
            if(!cipher7800_frame_timing(c,&t)||!cipher7800_cpu_state(c,&cpu))break;
            output<<t.frame_number<<','<<t.rasters<<','<<t.cpu_cycles<<','<<t.cpu_steps<<','
                  <<t.cpu_available_slots<<','<<t.maria_stolen_slots<<','<<t.wsync_stalls<<','
                  <<t.dli_requests<<','<<t.riot_irq_entries<<','<<unsigned(cpu.halted)<<','<<cpu.pc<<'\n';
            if(cpu.halted){std::fprintf(stderr,"CPU halt after frame %ld opcode=%02X\n",i+1,unsigned(cpu.illegal_opcode));break;}
        }
        output.close();
        if(output.fail())break;
        rc=0;
    }while(false);
    cipher7800_destroy(c);
    return rc;
}
