// Optional *non-compatibility* smoke run. No ROMs or BIOS files are distributed.
// Usage: ./bin/rom_execution_smoke /path/to/game.a78 [path/to/bios.rom]
#include "cipher7800/core_api.h"
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
int main(int argc,char** argv){
    if(argc<2 || argc>3){std::cerr<<"Usage: "<<argv[0]<<" GAME.a78 [BIOS.rom]\n";return 2;}
    auto* core=cipher7800_create();if(!core)return 1;
    if(argc==3){
        std::ifstream f(argv[2],std::ios::binary);
        std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)),{});
        if(!cipher7800_load_bios_bytes(core,b.data(),b.size())){
            std::cerr<<"BIOS load failed: "<<cipher7800_last_error(core)<<"\n";cipher7800_destroy(core);return 1;
        }
    }
    if(!cipher7800_load_rom(core,argv[1])){
        std::cerr<<"ROM load failed: "<<cipher7800_last_error(core)<<"\n";cipher7800_destroy(core);return 1;
    }
    char title[256];cipher7800_rom_title(core,title,sizeof title);
    Cipher7800CpuState before{},after{};before.struct_size=after.struct_size=sizeof(before);
    cipher7800_cpu_state(core,&before);
    unsigned steps=0;
    for(;steps<40000;++steps)if(!cipher7800_step_instruction(core))break;
    cipher7800_cpu_state(core,&after);
    std::cout<<"ROM: "<<title<<"\nMapper supported: "<<cipher7800_mapper_supported(core)
        <<"\nCPU start PC: $"<<std::hex<<before.pc<<"\nCPU end PC: $"<<after.pc
        <<std::dec<<"\nInstructions executed: "<<steps
        <<"\nCPU halted: "<<unsigned(after.halted)
        <<"\nUnsupported opcode: $"<<std::hex<<unsigned(after.illegal_opcode)
        <<std::dec<<"\nNote: no game graphics/audio render and this is NOT a game boot/pass certification.\n";
    cipher7800_destroy(core);return 0;
}
