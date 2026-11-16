#include "Emulator.hpp"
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
    workingRam_.fill(0);maria_.reset();tia_.reset();riot_.reset();audio_.reset();timing_.reset();frameTiming_={};inputs_.reset();bus_.reset();
    if(!biosEnabled_)bus_.disableBiosOverlay();
    cartridge_.resetMapping();cpu_.reset(provisionalResetVector());
    // Reset must present a physically released controller and fire buttons
    // immediately. The frontend is not required to call setInputs before
    // the first BIOS/ROM instruction executes.
    setInputs(inputs_);
}
void Emulator::setInputs(const ConsoleInputs& in){
    inputs_=in;riot_.setInputs(in);
    // INPT0-3 are active-high in two-button mode; INPT4/5 active-low
    // in conventional single-button reads. TIA analog/keyboard timing remains pending.
    tia_.inputPins[0]=in.pressed[4]?0x80:0;
    tia_.inputPins[1]=in.pressed[5]?0x80:0;
    tia_.inputPins[2]=in.pressed[10]?0x80:0;
    tia_.inputPins[3]=in.pressed[11]?0x80:0;
    tia_.inputPins[4]=(in.pressed[4]||in.pressed[5])?0:0x80;
    tia_.inputPins[5]=(in.pressed[10]||in.pressed[11])?0:0x80;
}
unsigned Emulator::stepInstruction(){
    if(!cartridge_.loaded()||!cartridge_.supportedMapper())return 0;
    cpu_.irqLine=riot_.irqActive();
    const unsigned ticks=cpu_.step(bus_);
    riot_.tick(ticks);
    cpu_.irqLine=riot_.irqActive();
    audio_.advance(ticks,tia_,(cartridge_.pokeyAt(0x4000)||cartridge_.pokeyAt(0x0440)||cartridge_.pokeyAt(0x0450)||cartridge_.pokeyAt(0x0800))?&cartridge_.pokey():nullptr,
                   cartridge_.hasSecondPokey()?&cartridge_.secondPokey():nullptr);
    return ticks;
}
void Emulator::stepFrame(){
    if(!running()||cpu_.halted)return;
    timing_.pal=cartridge_.info().pal;
    audio_.cpuClock=timing_.pal?1773447u:1789773u;
    const unsigned totalRasters=timing_.pal?313:263;
    // 1.79 MHz/262.5x60 -> ~114 SALLY clocks per raster.  This is an
    // instruction-granularity scheduler; individual bus accesses are not phased.
    // 7800 scanlines span 113.5 SALLY clocks; alternate 114/113 to avoid
    // the systematic +0.44% speed error from a constant 114 budget.
    maria_.pal=timing_.pal;
    maria_.startFrame();maria_.clearFrame();
    FrameTimingStats frame{};
    frame.rasters=totalRasters;
    const uint64_t startingCpuCycles=cpu_.cycles;
    uint64_t cpuBudget=cpu_.cycles;
    const unsigned activeEnd=maria_.lastActiveRaster();
    for(unsigned raster=0;raster<totalRasters&&!cpu_.halted;++raster){
        const unsigned clocksPerRaster=(raster&1)?113u:114u;
        timing_.scanline=uint16_t(raster);
        maria_.setVblank(raster<16 || raster>activeEnd);
        // MARIA cannot claim the bus immediately at the scanline boundary.
        // The hardware gives SALLY seven fast CPU cycles before DMA starts
        // (28 of the 454 MARIA clocks per scanline). Preserve this ordering:
        // CPU writes to CTRL, DPP, and palette registers in the HBLANK
        // head-start can affect the following MARIA DMA pass.
        constexpr unsigned preDmaSlots=7;
        const unsigned head=std::min(preDmaSlots,clocksPerRaster);
        bool wsyncStalled=false;
        auto runCpu=[&](){
            unsigned guard=0;
            while(cpu_.cycles<cpuBudget&&!cpu_.halted&&guard++<100){
                cpu_.irqLine=riot_.irqActive();
                if(cpu_.irqLine && !(cpu_.status&4u) && !cpu_.nmiPending)++frame.riotIrqEntries;
                const unsigned step=cpu_.step(bus_);
                if(!step)break;
                ++frame.cpuSteps;
                if(maria_.consumeWsync()||tia_.wsync){
                    ++frame.wsyncStalls;
                    tia_.wsync=false;
                    wsyncStalled=true;
                    // The current raster's remaining credit is lost,
                    // including slots that would have followed DMA.
                    cpuBudget=cpu_.cycles;
                    break;
                }
            }
        };
        cpuBudget+=head;
        runCpu();
        // The RIOT countdown is driven by the system clock.  Advance its
        // pre-DMA phase before the DMA phase, so reads in the post-DMA
        // CPU window observe underflows that occurred during bus stealing.
        riot_.tick(head);
        unsigned dma=0;
        if(raster>=15 && raster<=activeEnd)dma=maria_.renderScanline(bus_,raster);
        // The seven initial CPU slots are physically unavailable for DMA.
        // Keep the original coarse CPU-cycle approximation for the rest of
        // the line until phase-level RDY and slow I/O arbitration exist.
        const unsigned stolen=std::min(dma,clocksPerRaster-head);
        frame.mariaStolenSlots+=stolen;
        riot_.tick(stolen);
        const unsigned available=clocksPerRaster-stolen;
        frame.cpuAvailableSlots+=available;
        // A DLI is asserted when MARIA finishes DMA. An NMI that arrives
        // during DMA cannot be serviced by SALLY until it regains the bus.
        if(maria_.dliPending){cpu_.nmiPending=true;maria_.dliPending=false;++frame.dliRequests;}
        if(!wsyncStalled){
            cpuBudget+=available-head;
            runCpu();
        }
        // The RIOT timer receives its independent system clock even when
        // CPU execution is suspended by MARIA DMA or WSYNC. This is still
        // raster-quantized, not a pin-level /phi2 simulation.
        riot_.tick(available-head);
        // One audio-clock slice per raster, including MARIA DMA and WSYNC
        // stalls; avoids speeding sound up when CPU instructions are stolen.
        audio_.advance(clocksPerRaster,tia_,(cartridge_.pokeyAt(0x4000)||cartridge_.pokeyAt(0x0440)||cartridge_.pokeyAt(0x0450)||cartridge_.pokeyAt(0x0800))?&cartridge_.pokey():nullptr,
                   cartridge_.hasSecondPokey()?&cartridge_.secondPokey():nullptr);
    }
    maria_.setVblank(true);
    timing_.scanline=0;
    ++timing_.frames;
    frame.cpuCycles=cpu_.cycles-startingCpuCycles;
    frame.frameNumber=timing_.frames;
    frameTiming_=frame;
}
}
