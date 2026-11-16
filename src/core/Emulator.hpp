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
    void reset();
    // User-selectable power-on BIOS overlay. Affects the next reset vector,
    // not the stored BIOS bytes. Selection persists across ROM load/reset.
    void setBiosEnabled(bool enabled){if(biosEnabled_!=enabled){biosEnabled_=enabled;reset();}}
    bool biosEnabled() const{return biosEnabled_;}
    void setFixedBank6Override(bool enabled){
        if(cartridge_.forceFixedBank6()!=enabled){cartridge_.setForceFixedBank6(enabled);reset();}
    }
    bool fixedBank6Override() const{return cartridge_.forceFixedBank6();}
    void setPaused(bool pause){paused_=pause;}
    bool paused() const{return paused_;}
    bool romLoaded() const {return cartridge_.loaded();}
    bool biosAvailable() const{return bios_.available();}
    bool running() const{return cartridge_.loaded()&&cartridge_.supportedMapper()&&!paused_;}
    void stepFrame();
    unsigned stepInstruction();
    void setInputs(const ConsoleInputs& in);
    void setAudioMuted(bool muted){audio_.muted=muted;}
    uint32_t audioRate() const{return audio_.sampleRate;}
    unsigned nominalFps() const{return cartridge_.info().pal?50:60;}
    size_t audioAvailable() const{return audio_.available();}
    size_t readAudio(int16_t* dst,size_t n){return audio_.readSamples(dst,n);}
    const Cartridge& cartridge() const{return cartridge_;}
    const Maria& maria()const{return maria_;}
    const Cpu6502C& cpu() const{return cpu_;}
    MemoryBus& bus(){return bus_;}
    const MemoryBus& bus() const{return bus_;}
    const VideoTiming& timing()const{return timing_;}
    const FrameTimingStats& frameTiming() const {return frameTiming_;}
    const std::array<uint32_t,Maria::Width*Maria::Height>& framebuffer()const{return maria_.framebuffer;}
private:
    uint16_t provisionalResetVector() const;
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
    bool paused_=false;
    bool biosEnabled_=true;
};
}
