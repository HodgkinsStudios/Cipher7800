#define CIPHER7800_CORE_BUILD
#include "cipher7800/core_api.h"
#include "Emulator.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <exception>
#include <new>
#include <string>
struct Cipher7800Core {
    cipher7800::Emulator emulator;
    std::string lastError;
};
extern "C" {
uint32_t cipher7800_api_version(void){return 0x00010009u;}
unsigned cipher7800_official_opcode_count(void){return cipher7800::Cpu6502C::officialOpcodesImplemented();}
Cipher7800Core* cipher7800_create(void){try{return new Cipher7800Core();}catch(...){return nullptr;}}
void cipher7800_destroy(Cipher7800Core* c){delete c;}
int cipher7800_load_rom(Cipher7800Core* c,const char* path){if(!c||!path)return 0;try{return c->emulator.loadRom(path,c->lastError)?1:0;}catch(const std::exception& ex){c->lastError=ex.what();return 0;}catch(...){c->lastError="Unspecified core error";return 0;}}
int cipher7800_load_rom_bytes(Cipher7800Core* c,const uint8_t* p,size_t n,const char* label){if(!c||!p||!label)return 0;try{return c->emulator.loadRomMemory(p,n,label,c->lastError);}catch(const std::exception& ex){c->lastError=ex.what();return 0;}catch(...){c->lastError="Unspecified core error";return 0;}}
int cipher7800_load_bios_bytes(Cipher7800Core* c,const uint8_t* p,size_t n){if(!c||!p)return 0;try{return c->emulator.loadBiosMemory(p,n,c->lastError);}catch(const std::exception& ex){c->lastError=ex.what();return 0;}catch(...){c->lastError="Unspecified core error";return 0;}}
int cipher7800_load_bios(Cipher7800Core* c,const char* path){if(!c||!path)return 0;try{return c->emulator.loadBios(path,c->lastError)?1:0;}catch(const std::exception& ex){c->lastError=ex.what();return 0;}catch(...){c->lastError="Unspecified core error";return 0;}}
int cipher7800_load_saved_bios(Cipher7800Core* c){if(!c)return 0;try{return c->emulator.tryLoadSavedBios(c->lastError)?1:0;}catch(const std::exception& ex){c->lastError=ex.what();return 0;}catch(...){c->lastError="Unspecified core error";return 0;}}
const char* cipher7800_last_error(const Cipher7800Core* c){return c?c->lastError.c_str():"Invalid core handle";}
void cipher7800_reset(Cipher7800Core* c){if(c)c->emulator.reset();}
void cipher7800_pause(Cipher7800Core* c,int p){if(c)c->emulator.setPaused(p!=0);}
int cipher7800_is_paused(const Cipher7800Core* c){return c&&c->emulator.paused();}
int cipher7800_rom_loaded(const Cipher7800Core* c){return c&&c->emulator.romLoaded();}
int cipher7800_bios_available(const Cipher7800Core* c){return c&&c->emulator.biosAvailable();}
void cipher7800_set_bios_enabled(Cipher7800Core* c,int enabled){if(c)c->emulator.setBiosEnabled(enabled!=0);}
int cipher7800_bios_enabled(const Cipher7800Core* c){return c?c->emulator.biosEnabled():0;}
void cipher7800_set_fixed_bank6_override(Cipher7800Core* c,int enabled){
    if(c)c->emulator.setFixedBank6Override(enabled!=0);
}
int cipher7800_fixed_bank6_override(const Cipher7800Core* c){
    return c?c->emulator.fixedBank6Override():0;
}
int cipher7800_running(const Cipher7800Core* c){return c&&c->emulator.running();}
int cipher7800_mapper_supported(const Cipher7800Core* c){return c&&c->emulator.romLoaded()&&c->emulator.cartridge().supportedMapper();}
void cipher7800_set_inputs(Cipher7800Core* c,uint16_t actions){if(!c)return;cipher7800::ConsoleInputs in;for(unsigned i=0;i<in.pressed.size();++i)in.pressed[i]=((actions>>i)&1)!=0;c->emulator.setInputs(in);}
void cipher7800_step_frame(Cipher7800Core* c){if(c)c->emulator.stepFrame();}
unsigned cipher7800_step_instruction(Cipher7800Core* c){return c?c->emulator.stepInstruction():0;}
uint64_t cipher7800_frame_count(const Cipher7800Core* c){return c?c->emulator.timing().frames:0;}
int cipher7800_cpu_state(const Cipher7800Core* c,Cipher7800CpuState* s){
    if(!c||!s||s->struct_size<sizeof(Cipher7800CpuState))return 0;
    const auto& x=c->emulator.cpu();
    s->pc=x.pc;s->a=x.a;s->x=x.x;s->y=x.y;s->sp=x.sp;s->status=x.status;
    s->halted=x.halted;s->illegal_opcode=x.illegalOpcode;s->cycles=x.cycles;return 1;
}
int cipher7800_frame_timing(const Cipher7800Core* c,Cipher7800FrameTiming* out){
    if(!c||!out||out->struct_size<sizeof(Cipher7800FrameTiming))return 0;
    const auto& f=c->emulator.frameTiming();
    out->rasters=f.rasters;
    out->frame_number=f.frameNumber;
    out->cpu_cycles=f.cpuCycles;
    out->cpu_steps=f.cpuSteps;
    out->cpu_available_slots=f.cpuAvailableSlots;
    out->maria_stolen_slots=f.mariaStolenSlots;
    out->wsync_stalls=f.wsyncStalls;
    out->dli_requests=f.dliRequests;
    out->riot_irq_entries=f.riotIrqEntries;
    return 1;
}
int cipher7800_maria_line_detail(const Cipher7800Core* c,unsigned row,Cipher7800MariaLineDetail* out){
    if(!c||!out||row>=cipher7800::Maria::Height||out->struct_size<sizeof(Cipher7800MariaLineDetail))return 0;
    const auto& t=c->emulator.maria().scanlineTrace[row];
    out->raster=uint16_t(row+c->emulator.maria().firstDisplayRaster());
    out->dll_entry_address=t.dllEntryAddress;
    out->display_list_start=t.displayList;
    out->display_list_end=t.displayListEnd;
    out->zero_graphics_bytes=t.zeroGraphicsBytes;
    out->nonzero_graphics_bytes=t.nonzeroGraphicsBytes;
    out->hole_graphics_bytes=t.holeGraphicsBytes;
    out->new_zone=t.beganNewZone?1:0;
    out->stop_reason=t.stopReason;
    out->zone_flags=t.zoneFlags;
    out->ctrl=t.ctrl;
    return 1;
}
int cipher7800_maria_line_trace(const Cipher7800Core* c,unsigned row,Cipher7800MariaLineTrace* out){
    if(!c||!out||row>=cipher7800::Maria::Height||out->struct_size<sizeof(Cipher7800MariaLineTrace))return 0;
    const auto& t=c->emulator.maria().scanlineTrace[row];
    out->raster=uint16_t(row+c->emulator.maria().firstDisplayRaster());
    out->display_list=t.displayList;
    out->character_map=t.mapBase;
    out->headers=t.headers;
    out->direct_bytes=t.directBytes;
    out->character_map_reads=t.mapBytes;
    out->character_graphics_reads=t.characterBytes;
    out->occupied_pixels=t.occupiedPixels;
    out->zone_offset=t.zoneOffset;
    out->zone_flags=t.zoneFlags;
    out->ctrl=t.ctrl;
    out->dma_enabled=t.dmaEnabled?1:0;
    out->dma_clocks=t.dmaClocks;
    return 1;
}
int cipher7800_maria_stats(const Cipher7800Core* c,Cipher7800MariaStats* stats){
    if(!c||!stats||stats->struct_size<sizeof(Cipher7800MariaStats))return 0;
    const auto& m=c->emulator.maria();
    stats->maria_dma_clocks=m.dmaMariaCycles;
    stats->zones_loaded=m.zoneLoads;
    stats->dli_signals=m.dliSignals;
    stats->clipped_graphics_bytes=m.clippedGraphicsBytes;
    return 1;
}
uint8_t cipher7800_debug_read(Cipher7800Core* c,uint16_t a){return c?c->emulator.bus().read(a):0xff;}
void cipher7800_debug_write(Cipher7800Core* c,uint16_t a,uint8_t v){if(c)c->emulator.bus().write(a,v);}
void cipher7800_rom_title(const Cipher7800Core* c,char* out,size_t n){
    if(!out||!n)return;
    const std::string value=c&&c->emulator.romLoaded()?c->emulator.cartridge().info().title:"";
    const size_t count=std::min(n-1,value.size());std::memcpy(out,value.data(),count);out[count]=0;
}
unsigned cipher7800_frame_width(void){return cipher7800::Maria::Width;}
unsigned cipher7800_frame_height(void){return cipher7800::Maria::Height;}
int cipher7800_copy_frame_argb(const Cipher7800Core* c,uint32_t* out,size_t len){
    if(!c||!out||len<size_t(cipher7800::Maria::Width)*cipher7800::Maria::Height)return 0;
    std::copy_n(c->emulator.framebuffer().data(),size_t(cipher7800::Maria::Width)*cipher7800::Maria::Height,out);
    return 1;
}
unsigned cipher7800_video_nominal_fps(const Cipher7800Core* c){return c?c->emulator.nominalFps():60;}
unsigned cipher7800_audio_rate(const Cipher7800Core* c){return c?c->emulator.audioRate():0;}
size_t cipher7800_audio_available(const Cipher7800Core* c){return c?c->emulator.audioAvailable():0;}
size_t cipher7800_audio_read_s16(Cipher7800Core* c,int16_t* out,size_t capacity){return c?c->emulator.readAudio(out,capacity):0;}
void cipher7800_audio_mute(Cipher7800Core* c,int mute){if(c)c->emulator.setAudioMuted(mute!=0);}

}
