#include "Emulator.hpp"
#include <algorithm>
#include <cstdlib>
namespace cipher7800 {
Emulator::Emulator() : bus_(workingRam_,tia_,maria_,riot_,bios_,cartridge_) {reset();}
bool Emulator::loadRom(const std::filesystem::path& path,std::string& error){
    if(!cartridge_.load(path,error))return false;
    reset();return true;
}
bool Emulator::loadRomMemory(const uint8_t* bytes,std::size_t len,const std::string& label,std::string& error){
    if(!cartridge_.loadMemory(bytes,len,label,error))return false;
    reset();return true;
}
bool Emulator::loadBiosMemory(const uint8_t* bytes,std::size_t len,std::string& error){
    if(!bios_.loadMemory(bytes,len,error))return false;
    reset();return true;
}
bool Emulator::loadBios(const std::filesystem::path& path,std::string& error){
    if(!bios_.import(path,error))return false;
    reset();return true;
}
bool Emulator::tryLoadSavedBios(std::string& error){
    const bool ok=bios_.loadExisting(error);if(ok)reset();return ok;
}
uint16_t Emulator::provisionalResetVector() const{
    return uint16_t(bus_.read(0xfffc)) | (uint16_t(bus_.read(0xfffd))<<8);
}
void Emulator::reset(){
    bios_.selectRegion(palRegion());
    nativeEntryFrame_=0;workingRam_.fill(0);maria_.reset();tia_.reset();riot_.reset();audio_.reset();timing_.reset();frameTiming_={};cpuDebt_=0;cpuSuspended_=false;inputs_.reset();bus_.reset(biosEnabled_&&bios_.available(),expansionType());
    cartridge_.resetMapping();cpu_.reset(provisionalResetVector());
    timing_.pal=palRegion();
    maria_.pal=timing_.pal;
    audio_.cpuClock=timing_.pal?1773447u:1789773u;
    // Reset must present a physically released controller and fire buttons
    // immediately. The frontend is not required to call setInputs before
    // the first BIOS/ROM instruction executes.
    setDifficultySwitches(difficultySwitches_);
    for(unsigned p=0;p<2;++p){auto& gun=lightGuns_[p];gun.trigger=false;gun.x=gun.y=-1;gun.holdUntil=0;if(gun.connected)tia_.setTriggerPin(p,0x80);}
    paddleButtons_.fill(false);
    setInputs(inputs_);
}
void Emulator::setInputs(const ConsoleInputs& in){
    inputs_=in;
    ConsoleInputs portInputs=in;
    // XG-1 trigger drives joystick pin 1 (Up) HIGH when pressed. Other
    // direction pins are not joystick contacts. The optical sensor is on
    // the ordinary active-low trigger line, not a duplicate fire button.
    for(unsigned p=0;p<2;++p)if(lightGuns_[p].connected){
        for(unsigned j=0;j<6;++j)portInputs.pressed[p*6+j]=false;
        portInputs.pressed[p*6]=!lightGuns_[p].trigger;
    }
    for(unsigned p=0;p<2;++p)if(paddlesConnected(p)){
        for(unsigned j=0;j<6;++j)portInputs.pressed[p*6+j]=false;
        portInputs.pressed[p*6+3]=paddleButtons_[p*2];
        portInputs.pressed[p*6+2]=paddleButtons_[p*2+1];
    }
    riot_.setInputs(portInputs);
    for(unsigned p=0;p<2;++p){
        tia_.inputPins[p*2]=portInputs.pressed[p*6+4]?0x80:0;
        tia_.inputPins[p*2+1]=portInputs.pressed[p*6+5]?0x80:0;
        if(!lightGuns_[p].connected)
            tia_.setTriggerPin(p,(portInputs.pressed[p*6+4]||portInputs.pressed[p*6+5])?0:0x80);
    }
}
void Emulator::setLightGun(unsigned port,bool connected,int x,int y,bool trigger){
    if(port>=2)return;
    auto& gun=lightGuns_[port];
    if(connected)tia_.setPaddles(port,false,0,0);
    gun.connected=connected;gun.trigger=connected&&trigger;
    gun.x=(x>=0&&x<Maria::Width&&y>=0&&y<Maria::Height)?x:-1;
    gun.y=gun.x>=0?y:-1;
    gun.holdUntil=0;
    if(connected)tia_.setTriggerPin(port,0x80);
    setInputs(inputs_);
}
void Emulator::setPaddles(unsigned port,bool connected,uint16_t first,uint16_t second,bool fireFirst,bool fireSecond){
    if(port>=2)return;
    if(connected)lightGuns_[port]={};
    tia_.setPaddles(port,connected,first,second);
    paddleButtons_[port*2]=connected&&fireFirst;paddleButtons_[port*2+1]=connected&&fireSecond;
    setInputs(inputs_);
}
void Emulator::advanceLightGuns(unsigned raster,unsigned oldClocks,unsigned newClocks){
    // Digital approximation of a CRT light sensor, NOT a calibrated XG-1
    // analog circuit. Observe only newly rendered pixels in a small optical
    // aperture; a bright spot produces a short low pulse, including during DMA.
    // The TIA's existing VBLANK latch naturally retains a pulse if requested.
    constexpr int radiusX=8,radiusY=2;
    constexpr unsigned pulseClocks=24;
    const int y=int(raster)-int(maria_.firstDisplayRaster());
    const unsigned from=oldClocks>134?std::min(320u,oldClocks-134):0;
    const unsigned to=newClocks>134?std::min(320u,newClocks-134):0;
    for(unsigned p=0;p<2;++p){
        auto& gun=lightGuns_[p];if(!gun.connected)continue;
        // holdUntil is relative to this physical raster, including any
        // pulse carried across horizontal blank from the preceding raster.
        if(gun.x>=0&&y>=0&&y<Maria::Height&&std::abs(y-gun.y)<=radiusY&&bus_.mariaVideoSelected()){
            const int start=std::max(int(from),gun.x-radiusX),end=std::min(int(to),gun.x+radiusX+1);
            for(int x=start;x<end;++x){
                const uint32_t rgb=maria_.framebuffer[size_t(y)*Maria::Width+unsigned(x)];
                const unsigned luma=(77*((rgb>>16)&255)+150*((rgb>>8)&255)+29*(rgb&255))>>8;
                if(luma>=128){gun.holdUntil=134u+unsigned(x)+1u+pulseClocks;tia_.setTriggerPin(p,0);}
            }
        }
        tia_.setTriggerPin(p,gun.holdUntil>newClocks?0:0x80);
    }
}
unsigned Emulator::stepInstruction(){
    if(!hasBootSource())return 0;
    if(!cpuSuspended_)cpu_.irqLine=bus_.irqActive();
    auto advance=[&](unsigned slots){
        riot_.tick(slots);tia_.tickPaddles(slots);
        audio_.advance(slots,tia_,(cartridge_.pokeyAt(0x4000)||cartridge_.pokeyAt(0x0440)||cartridge_.pokeyAt(0x0450)||cartridge_.pokeyAt(0x0800))?&cartridge_.pokey():nullptr,
                       cartridge_.hasSecondPokey()?&cartridge_.secondPokey():nullptr,
                       bus_.ym2151().present()?&bus_.ym2151():nullptr,
                       bus_.expansion().attached()?&bus_.expansion().pokey():nullptr,
                       bus_.expansion().xm()?&bus_.expansion().ym():nullptr,bus_.covoxAmplitude());
    };
    bus_.setCpuClock([&](unsigned slots){advance(slots);return slots;});
    const unsigned ticks=cpu_.step(bus_);
    bus_.finishCpuInstruction();
    cpuSuspended_=false;
    bus_.setCpuClock({});
    if(ticks>bus_.cpuClocked())advance(ticks-bus_.cpuClocked());
    cpu_.irqLine=bus_.irqActive();
    if(bus_.nativeOpcodeSeen()&&!nativeEntryFrame_)nativeEntryFrame_=timing_.frames+1;
    return ticks;
}
void Emulator::stepFrame(){
    if(!running()||cpu_.halted)return;
    timing_.pal=palRegion();
    audio_.cpuClock=timing_.pal?1773447u:1789773u;
    const unsigned totalRasters=timing_.pal?313:263;
    // 1.79 MHz/262.5x60 -> ~114 SALLY clocks per raster.  This is an
    // bus-window scheduler: an instruction can suspend before an access
    // at DMA or raster boundaries, without repeating prior side effects.
    // 7800 scanlines span 113.5 SALLY clocks; alternate 114/113 to avoid
    // the systematic +0.44% speed error from a constant 114 budget.
    maria_.pal=timing_.pal;
    maria_.startFrame();maria_.clearFrame();
    FrameTimingStats frame{};
    frame.rasters=totalRasters;
    const uint64_t startingCpuCycles=cpu_.cycles;
    const unsigned activeEnd=maria_.lastActiveRaster();
    auto* pokey=cartridge_.pokeyAt(0x4000)||cartridge_.pokeyAt(0x0440)||cartridge_.pokeyAt(0x0450)||cartridge_.pokeyAt(0x0800)?&cartridge_.pokey():nullptr;
    auto* extra=cartridge_.hasSecondPokey()?&cartridge_.secondPokey():nullptr;
    auto* fm=bus_.ym2151().present()?&bus_.ym2151():nullptr;
    auto* expansionPokey=bus_.expansion().attached()?&bus_.expansion().pokey():nullptr;
    auto* expansionFm=bus_.expansion().xm()?&bus_.expansion().ym():nullptr;

    for(unsigned raster=0;raster<totalRasters&&!cpu_.halted;++raster){
        // Both supported raster counts are odd; retain half-clock phase
        // across frame boundaries instead of restarting it every frame.
        const unsigned clocksPerRaster=((raster+timing_.frames)&1u)?113u:114u;
        timing_.scanline=uint16_t(raster);
        maria_.setVblank(raster<16 || raster>=activeEnd);
        maria_.beginRaster(raster);
        unsigned rasterClocks=0;
        auto advance=[&](unsigned slots){
            if(!slots)return;
            riot_.tick(slots);tia_.tickPaddles(slots);audio_.advance(slots,tia_,pokey,extra,fm,expansionPokey,expansionFm,bus_.covoxAmplitude());
            const unsigned oldClocks=rasterClocks*4u;
            rasterClocks+=slots;
            maria_.displayUntil(raster,rasterClocks*4u,bus_.mariaVideoSelected());
            if(lightGuns_[0].connected||lightGuns_[1].connected)advanceLightGuns(raster,oldClocks,rasterClocks*4u);
        };
        constexpr unsigned head=7;
        bool wsyncStalled=false;
        // The interpreter can yield before a bus access. A snapshot contains
        // architectural registers; the bus transcript contains committed I/O.
        // Replaying the interpreter after DMA never repeats a read or write.
        auto runCpu=[&](unsigned slots){
            const unsigned carried=std::min(slots,cpuDebt_);
            advance(carried);slots-=carried;cpuDebt_-=carried;
            auto advanceCpu=[&](unsigned clocks){
                const unsigned elapsed=std::min(clocks,slots);
                advance(elapsed);slots-=elapsed;return elapsed;
            };
            bus_.setCpuClock(advanceCpu);
            while(slots&&!cpu_.halted&&!wsyncStalled){
                if(!cpuSuspended_){
                    cpu_.irqLine=bus_.irqActive();
                    if(cpu_.irqRequested()&&!cpu_.nmiPending){
                        const auto sources=cpu_.irqPollValid?cpu_.irqSampledSources:bus_.irqSources();
                        if(sources&MemoryBus::IrqRiot)++frame.riotIrqEntries;
                        if(sources&MemoryBus::IrqPokey1)++frame.pokey1IrqEntries;
                        if(sources&MemoryBus::IrqPokey2)++frame.pokey2IrqEntries;
                        if(sources&MemoryBus::IrqYm)++frame.ymIrqEntries;
                    }
                }
                const Cpu6502C snapshot=cpu_;
                unsigned step=0;
                try {step=cpu_.step(bus_);}
                catch(const MemoryBus::WindowEnd&){
                    cpu_=snapshot;cpuSuspended_=true;break;
                }
                bus_.finishCpuInstruction();cpuSuspended_=false;
                if(!step)break;
                ++frame.cpuSteps;
                if(step>bus_.cpuClocked()){
                    const unsigned residual=step-bus_.cpuClocked();
                    cpuDebt_+=residual-advanceCpu(residual);
                }
                const bool mariaWsync=maria_.consumeWsync();
                if(mariaWsync||tia_.wsync){
                    ++frame.wsyncStalls;tia_.wsync=false;wsyncStalled=true;
                    cpuDebt_=0;
                }
            }
            bus_.setCpuClock({});
            advance(slots);
        };
        runCpu(head);
        unsigned grantedHead=head;
        // MARIA requests HALT at the nominal head boundary. An I/O cycle
        // already in progress must finish before its address/data disappear.
        // Only the remaining part of that access is granted, never an entire
        // instruction or a new access. Quantized to existing base-clock slots.
        if(bus_.mariaEnabled()&&bus_.haltEnabled()&&maria_.dmaEnabled()&&raster>=15&&raster<activeEnd&&cpuSuspended_&&!wsyncStalled){
            const unsigned tail=bus_.remainingStartedAccessClocks();
            if(tail){runCpu(tail);grantedHead+=tail;}
        }
        unsigned dma=0;
        if(bus_.mariaEnabled()&&raster>=15 && raster<=activeEnd)dma=maria_.prepareRaster(bus_,raster,(grantedHead-head)*4u);
        const unsigned stolen=bus_.haltEnabled()?std::min(dma,clocksPerRaster-grantedHead):0u;
        frame.mariaStolenSlots+=stolen;
        advance(stolen);
        const unsigned available=clocksPerRaster-stolen;
        frame.cpuAvailableSlots+=available;
        if(maria_.dliPending){
            if(cpuSuspended_)bus_.raiseNmiEdge();else cpu_.nmiPending=true;
            maria_.dliPending=false;++frame.dliRequests;
        }
        if(wsyncStalled)advance(available-grantedHead);
        else runCpu(available-grantedHead);
        maria_.displayUntil(raster,454u,bus_.mariaVideoSelected());
        if(rasterClocks*4u<454u&&(lightGuns_[0].connected||lightGuns_[1].connected))advanceLightGuns(raster,rasterClocks*4u,454u);
        // A sensor pulse is not gated by HSYNC. Its deadline can extend
        // beyond the 454-master-clock raster, so carry the remaining
        // interval into the next raster. No additional optical samples are
        // generated during blanking.
        for(unsigned p=0;p<2;++p)if(lightGuns_[p].connected){
            auto& gun=lightGuns_[p];
            gun.holdUntil=gun.holdUntil>454u?gun.holdUntil-454u:0u;
            tia_.setTriggerPin(p,gun.holdUntil?0:0x80);
        }
    }
    for(unsigned p=0;p<2;++p)if(lightGuns_[p].connected){lightGuns_[p].holdUntil=0;tia_.setTriggerPin(p,0x80);}
    maria_.setVblank(true);
    timing_.scanline=0;
    ++timing_.frames;
    if(bus_.nativeOpcodeSeen()&&!nativeEntryFrame_)nativeEntryFrame_=timing_.frames;
    frame.cpuCycles=cpu_.cycles-startingCpuCycles;
    frame.frameNumber=timing_.frames;
    frameTiming_=frame;
}
}
