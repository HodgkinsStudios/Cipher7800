#pragma once
#include "cipher7800/core_api.h"
#include <cstdint>
#include <stdexcept>
#include <string>
#include <array>
namespace cipher7800 {
struct ConsoleInputs { std::array<bool,15> pressed{}; };
// This C++ comfort adapter exists ONLY in the frontend and calls the public C ABI.
// Frontend never includes or links internal emulator headers.
class CoreClient {
public:
    CoreClient():core_(cipher7800_create()){
        if(!core_)throw std::runtime_error("Could not allocate Cipher7800 core");
        if(cipher7800_api_version()>>16!=1)throw std::runtime_error("Incompatible Cipher7800 core API");
    }
    ~CoreClient(){cipher7800_destroy(core_);}
    CoreClient(const CoreClient&)=delete;
    CoreClient& operator=(const CoreClient&)=delete;
    bool loadRom(const std::string& p,std::string& err){const bool ok=cipher7800_load_rom(core_,p.c_str());err=cipher7800_last_error(core_);return ok;}
    bool loadBios(const std::string& p,std::string& err){const bool ok=cipher7800_load_bios(core_,p.c_str());err=cipher7800_last_error(core_);return ok;}
    bool tryLoadSavedBios(std::string& err){const bool ok=cipher7800_load_saved_bios(core_);err=cipher7800_last_error(core_);return ok;}
    bool loadHsc(const std::string& p,std::string& err){const bool ok=cipher7800_load_hsc(core_,p.c_str());err=cipher7800_last_error(core_);return ok;}
    bool hscAvailable()const{return cipher7800_hsc_available(core_)!=0;}
    void unloadHsc(){cipher7800_unload_hsc(core_);}
    bool loadHscNvram(const std::string& p,std::string& err){const bool ok=cipher7800_hsc_load_nvram(core_,p.c_str());err=cipher7800_last_error(core_);return ok;}
    bool saveHscNvram(const std::string& p,std::string& err){const bool ok=cipher7800_hsc_save_nvram(core_,p.c_str());err=cipher7800_last_error(core_);return ok;}
    void reset(){cipher7800_reset(core_);}
    void setPaused(bool p){cipher7800_pause(core_,p);}
    bool paused()const{return cipher7800_is_paused(core_);}
    bool romLoaded()const{return cipher7800_rom_loaded(core_);}
    bool biosAvailable()const{return cipher7800_bios_available(core_);}
    void setBiosEnabled(bool enabled){cipher7800_set_bios_enabled(core_,enabled?1:0);}
    bool biosEnabled()const{return cipher7800_bios_enabled(core_)!=0;}
    void setFixedBank6Override(bool enabled){cipher7800_set_fixed_bank6_override(core_,enabled?1:0);}
    bool fixedBank6Override()const{return cipher7800_fixed_bank6_override(core_)!=0;}
    unsigned expansionPolicy()const{return cipher7800_expansion_policy(core_);}
    unsigned expansionType()const{return cipher7800_expansion_type(core_);}
    void setExpansionPolicy(unsigned mode){cipher7800_set_expansion_policy(core_,mode);}
    unsigned regionPolicy()const{return cipher7800_region_policy(core_);}
    void setRegionPolicy(unsigned mode){cipher7800_set_region_policy(core_,mode);}
    unsigned bank6Policy()const{return cipher7800_bank6_policy(core_);}
    void setBank6Policy(unsigned mode){cipher7800_set_bank6_policy(core_,mode);}
    bool running()const{return cipher7800_running(core_);}
    uint64_t frameCount()const{return cipher7800_frame_count(core_);}
    bool hasVideoSource()const{return romLoaded()||running()||frameCount()!=0;}
    bool mapperSupported()const{return cipher7800_mapper_supported(core_);}
    void setDifficultySwitches(uint8_t mask){cipher7800_set_difficulty_switches(core_,mask);}
    uint8_t difficultySwitches()const{return cipher7800_difficulty_switches(core_);}
    void setLightGun(unsigned p,bool connected,int x,int y,bool trigger){cipher7800_set_lightgun(core_,p,connected,x,y,trigger);}
    void setPaddles(unsigned p,bool on,uint16_t a,uint16_t b,bool fa,bool fb){cipher7800_set_paddles(core_,p,on,a,b,fa,fb);}
    bool paddlesConnected(unsigned p)const{return cipher7800_paddles_connected(core_,p)!=0;}
    bool lightGunConnected(unsigned p)const{return cipher7800_lightgun_connected(core_,p)!=0;}
    void stepFrame(){cipher7800_step_frame(core_);}
    unsigned nominalFps()const{return cipher7800_video_nominal_fps(core_);}
    unsigned audioRate()const{return cipher7800_audio_rate(core_);}
    size_t readAudio(int16_t* ptr,size_t n){return cipher7800_audio_read_s16(core_,ptr,n);}
    size_t audioAvailable()const{return cipher7800_audio_available(core_);}
    bool copyFrame(uint32_t* pixels,size_t capacity)const{return cipher7800_copy_frame_argb(core_,pixels,capacity)!=0;}
    void setInputs(const ConsoleInputs& in){uint16_t m=0;for(unsigned i=0;i<in.pressed.size();++i)if(in.pressed[i])m|=uint16_t(1u<<i);cipher7800_set_inputs(core_,m);}
    std::string romTitle()const{char title[1024];cipher7800_rom_title(core_,title,sizeof(title));return title;}
private:
    Cipher7800Core* core_{};
};
}
