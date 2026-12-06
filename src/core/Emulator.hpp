#pragma once
#include "BiosStore.hpp"
#include "Cartridge.hpp"
#include "Hardware.hpp"
#include "MemoryBus.hpp"
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
namespace cipher7800 {
// A snapshot of the last completed frame's approximate scheduling.
// These are *not* bus-pin accurate cycle traces.
struct FrameTimingStats {
    uint64_t frameNumber=0;
    uint64_t cpuCycles=0, cpuSteps=0;
    uint64_t cpuAvailableSlots=0, mariaStolenSlots=0;
    uint64_t wsyncStalls=0, dliRequests=0, riotIrqEntries=0;
    uint64_t pokey1IrqEntries=0,pokey2IrqEntries=0,ymIrqEntries=0;
    unsigned rasters=0;
};
class Emulator {
public:
    Emulator();
    bool loadRom(const std::filesystem::path& path,std::string& error);
    bool loadRomMemory(const uint8_t* bytes,std::size_t len,const std::string& label,std::string& error);
    bool loadBios(const std::filesystem::path& path,std::string& error);
    bool loadBiosMemory(const uint8_t* bytes,std::size_t len,std::string& error);
    bool tryLoadSavedBios(std::string& error);
    bool loadHsc(const std::filesystem::path& path,std::string& error){if(!bus_.highScore().attachFile(path,error))return false;reset();return true;}
    bool loadHscMemory(const uint8_t* data,std::size_t size,std::string& error){if(!bus_.highScore().attach(data,size,error))return false;reset();return true;}
    void unloadHsc(){if(bus_.highScore().attached()){bus_.highScore().detach();reset();}}
    bool hscAvailable()const{return bus_.highScore().attached();}
    void reset();
    // User-selectable power-on BIOS overlay. Affects the next reset vector,
    // not the stored BIOS bytes. Selection persists across ROM load/reset.
    void setBiosEnabled(bool enabled){if(biosEnabled_!=enabled){biosEnabled_=enabled;reset();}}
    bool biosEnabled() const{return biosEnabled_;}
    void setFixedBank6Override(bool enabled){
        setBank6Policy(enabled?1:0);
    }
    bool fixedBank6Override() const{return cartridge_.forceFixedBank6();}
    void setBank6Policy(unsigned mode){if(mode<=2 && mode!=cartridge_.bank6Policy()){cartridge_.setBank6Policy(mode);reset();}}
    unsigned bank6Policy() const{return cartridge_.bank6Policy();}
    void setPaused(bool pause){paused_=pause;}
    bool paused() const{return paused_;}
    bool romLoaded() const {return cartridge_.loaded();}
    bool biosAvailable() const{return bios_.available();}
    bool hasBootSource() const{return cartridge_.loaded()?cartridge_.supportedMapper():biosEnabled_&&palRegion()&&bios_.bytes().size()==16384;}
    bool running() const{return hasBootSource()&&!paused_;}
    void stepFrame();
    unsigned stepInstruction();
    void setInputs(const ConsoleInputs& in);
    // Optional XG-1-style light sensor. Coordinates are native frame pixels;
    // negative coordinates represent an off-screen aim. Trigger is active high
    // on RIOT; the light sensor is independent and active low on TIA.
    void setLightGun(unsigned port,bool connected,int x,int y,bool trigger);
    void setPaddles(unsigned port,bool connected,uint16_t first,uint16_t second,bool fireFirst,bool fireSecond);
    bool paddlesConnected(unsigned port)const{return port<2&&tia_.paddleConnected[port];}
    bool lightGunConnected(unsigned port)const{return port<2&&lightGuns_[port].connected;}
    void setDifficultySwitches(uint8_t mask){difficultySwitches_=mask&3u;riot_.setDifficultySwitches(difficultySwitches_);}
    uint8_t difficultySwitches()const{return difficultySwitches_;}
    void setAudioMuted(bool muted){audio_.muted=muted;}
    uint32_t audioRate() const{return audio_.sampleRate;}
    // 0 = header auto, 1 = NTSC console, 2 = PAL console. Persistent BIOS
    // imports follow this timing choice; explicit memory BIOS overrides do not.
    void setRegionPolicy(unsigned mode){if(mode<=2&&mode!=regionPolicy_){regionPolicy_=mode;reset();}}
    unsigned regionPolicy() const{return regionPolicy_;}
    // 0 auto (A78 passthrough bit), 1 none, 2 XBoard, 3 XM.
    void setExpansionPolicy(unsigned mode){if(mode<=3&&mode!=expansionPolicy_){expansionPolicy_=mode;reset();}}
    unsigned expansionPolicy()const{return expansionPolicy_;}
    unsigned expansionType()const{return expansionPolicy_?expansionPolicy_:(cartridge_.requestsXm()?3:1);}
    bool palRegion() const{return regionPolicy_==2||(regionPolicy_==0&&(cartridge_.loaded()?cartridge_.info().pal:bios_.palOnly()));}
    unsigned nominalFps() const{return palRegion()?50:60;}
    size_t audioAvailable() const{return audio_.available();}
    size_t readAudio(int16_t* dst,size_t n){return audio_.readSamples(dst,n);}
    const Cartridge& cartridge() const{return cartridge_;}
    const Maria& maria()const{return maria_;}
    const Cpu6502C& cpu() const{return cpu_;}
    MemoryBus& bus(){return bus_;}
    const MemoryBus& bus() const{return bus_;}
    const VideoTiming& timing()const{return timing_;}
    uint64_t nativeEntryFrame()const{return nativeEntryFrame_;}
    const FrameTimingStats& frameTiming() const {return frameTiming_;}
    const std::array<uint32_t,Maria::Width*Maria::Height>& framebuffer()const{return maria_.framebuffer;}
private:
    uint16_t provisionalResetVector() const;
    void advanceLightGuns(unsigned raster,unsigned oldClocks,unsigned newClocks);
    struct LightGun {bool connected=false,trigger=false;int x=-1,y=-1;unsigned holdUntil=0;};
    std::array<LightGun,2> lightGuns_{};
    std::array<bool,4> paddleButtons_{};
    Cartridge cartridge_;
    BiosStore bios_;
    Cpu6502C cpu_;
    Maria maria_;
    Tia tia_;
    Riot6532 riot_;
    AudioPipeline audio_;
    VideoTiming timing_;
    FrameTimingStats frameTiming_{};
    ConsoleInputs inputs_;
    std::array<uint8_t,4096> workingRam_{};
    MemoryBus bus_;
    uint64_t nativeEntryFrame_=0;
    unsigned cpuDebt_=0; // residual internal cycles (if any)
    bool cpuSuspended_=false;
    uint8_t difficultySwitches_=3;
    bool paused_=false;
    bool biosEnabled_=true;
    unsigned regionPolicy_=0,expansionPolicy_=0;
};
}
