#pragma once
#include "BiosStore.hpp"
#include "Cartridge.hpp"
#include "Hardware.hpp"
#include "HighScoreCartridge.hpp"
#include "Ym2151.hpp"
#include "ExpansionBoard.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <utility>
namespace cipher7800 {
// CPU bus accesses may suspend at a window boundary. The small transcript
// preserves completed reads/writes while the interpreter reconstructs its
// local state; hardware side effects and peripheral clocks occur only once.
class MemoryBus {
public:
    MemoryBus(std::array<uint8_t,4096>& ram,Tia& tia,Maria& maria,Riot6532& riot,
              const BiosStore& bios,Cartridge& cartridge)
        : ram_(ram),tia_(tia),maria_(maria),riot_(riot),bios_(bios),cartridge_(cartridge) {reset();}
    void reset(bool realBiosBoot=false,unsigned expansionType=1) {
        // A deliberate direct-native launch represents an already configured
        // 7800; only a real BIOS launch starts with the power-on control latch.
        biosOverlay_=realBiosBoot;control_=realBiosBoot?0u:7u;
        controlLocked_=!realBiosBoot;controlWrites_=realBiosBoot?0u:2u;
        slowHalfCycles_=0;slowRemainder_=0;cpuClocked_=0;finishCpuInstruction();
        nativeOpcodeSeen_=false;nativeEntryPc_=0;dataBus_=0xff;nmiEdge_=false;
        ym_.reset(cartridge_.hasYm2151()&&cartridge_.supportedMapper());
        expansion_.reset(expansionType);
        covox_=128;
    }
    struct WindowEnd {};
    void beginCpuInstruction() { slowHalfCycles_=0; cpuClocked_=0; replayCursor_=0; }
    void finishCpuInstruction() { journalSize_=replayCursor_=partialClock_=0; vectorChoiceValid_=false; }
    void setCpuClock(std::function<unsigned(unsigned)> clock) { cpuClock_=std::move(clock); }
    unsigned cpuClocked() const { return cpuClocked_; }
    // HALT may take the shared bus only at the end of an already-started
    // SALLY bus cycle. A transcript with no partial clock is at a boundary.
    unsigned remainingStartedAccessClocks() const {
        return partialClock_?pendingAccess_.clocks-partialClock_:0u;
    }
    // IRQ state at completed bus cycles, retained across suspended/replayed accesses.
    uint8_t sampledIrqSources(bool earlyBranch=false)const{return journalSize_>=2?journal_[earlyBranch?0:journalSize_-2].irqSources:0;}
    bool sampledIrq(bool earlyBranch=false)const{return sampledIrqSources(earlyBranch)!=0;}
    // A DLI edge arriving while SALLY is suspended belongs to the live
    // bus, not the rolled-back architectural snapshot. Vector selection
    // is a one-shot decision after the fourth interrupt bus cycle.
    void raiseNmiEdge(){nmiEdge_=true;}
    bool selectNmiVector(){
        if(!vectorChoiceValid_){vectorNmi_=nmiEdge_;if(vectorNmi_)nmiEdge_=false;vectorChoiceValid_=true;}
        return vectorNmi_;
    }
    bool pollNmi(bool earlyBranch=false){
        if(journalSize_<2 || !journal_[earlyBranch?0:journalSize_-2].nmi)return false;
        nmiEdge_=false;return true;
    }
    uint8_t cpuRead(uint16_t address);
    uint8_t cpuFetchOpcode(uint16_t address);
    bool nativeOpcodeSeen()const{return nativeOpcodeSeen_;}
    uint16_t nativeEntryPc()const{return nativeEntryPc_;}
    void cpuWrite(uint16_t address,uint8_t value);
    unsigned consumeSlowCycles() const {
        const unsigned halves=slowHalfCycles_+slowRemainder_;
        slowRemainder_=halves%2u; slowHalfCycles_=0;
        return halves/2u;
    }
    void disableBiosOverlay() {biosOverlay_=false;}
    bool biosOverlay() const {return biosOverlay_;}
    uint8_t inptctrl() const {return control_;}
    bool mariaEnabled() const {return (control_&2u)!=0;}
    bool haltEnabled() const {return controlWrites_>=2u;}
    bool mariaVideoSelected() const {return mariaEnabled()&&!(control_&8u); }
    HighScoreCartridge& highScore(){return highScore_;}
    const HighScoreCartridge& highScore()const{return highScore_;}
    Ym2151& ym2151(){return ym_;}
    const Ym2151& ym2151()const{return ym_;}
    ExpansionBoard& expansion(){return expansion_;}
    const ExpansionBoard& expansion()const{return expansion_;}
    bool hscMapped(uint16_t a)const{return expansion_.hscEnabled()&&highScore_.mapped(a);}
    bool covoxMapped(uint16_t a)const{return mariaEnabled()&&a==0x0430u&&cartridge_.hasCovox()&&cartridge_.supportedMapper();}
    int covoxAmplitude()const{return covoxMapped(0x0430u)?(int(covox_)-128)*128:0;}
    bool ymMapped(uint16_t a)const{return mariaEnabled()&&ym_.present()&&!expansion_.ioClaimed(a)&&a>=0x0460u&&a<=0x0461u;}
    bool ymIrqActive()const{return mariaEnabled()&&cartridge_.ymIrqWired()&&ym_.irqActive();}
    enum IrqSource : uint8_t { IrqRiot=1, IrqPokey1=2, IrqPokey2=4, IrqYm=8 };
    uint8_t irqSources()const{
        // Expansion-board audio IRQ pins are not connected in the chosen
        // XM/XBoard reference profiles. Direct cartridge header wiring is
        // a separate physical signal, not a function of the I/O select.
        return uint8_t((riot_.irqActive()?IrqRiot:0)|
            (mariaEnabled()?(cartridge_.pokeyIrqMask()<<1):0)|(ymIrqActive()?IrqYm:0));
    }
    bool irqActive()const{return irqSources()!=0;}
    uint8_t read(uint16_t address) const;
    uint8_t dmaRead(uint16_t address) const;
    void write(uint16_t address,uint8_t value);
private:
    struct Access { uint16_t address; uint8_t value; bool write, slow; unsigned clocks; uint8_t irqSources=0; bool nmi=false; };
    std::array<Access,16> journal_{};
    Access pendingAccess_{};
    bool nmiEdge_=false,vectorChoiceValid_=false,vectorNmi_=false;
    unsigned journalSize_=0,replayCursor_=0,partialClock_=0;
    bool slowAccess(uint16_t address) const;
    uint8_t cpuReadPins(uint16_t address) const;
    Access clockCpuAccess(uint16_t address, bool write, uint8_t value);
    void recordAccess(Access access);
    std::function<unsigned(unsigned)> cpuClock_;
    mutable unsigned cpuClocked_=0;
    std::array<uint8_t,4096>& ram_;
    Tia& tia_;
    Maria& maria_;
    Riot6532& riot_;
    const BiosStore& bios_;
    Cartridge& cartridge_;
    HighScoreCartridge highScore_;
    Ym2151 ym_;
    uint8_t covox_=128;
    ExpansionBoard expansion_;
    bool biosOverlay_=true;
    uint8_t control_=0;
    bool controlLocked_=false;
    unsigned controlWrites_=0;
    // Last driven byte; CPU transcript replay never drives the bus again.
    mutable uint8_t dataBus_=0xff;
    bool nativeOpcodeSeen_=false;
    uint16_t nativeEntryPc_=0;
    mutable unsigned slowHalfCycles_=0;
    mutable unsigned slowRemainder_=0;
};
}
