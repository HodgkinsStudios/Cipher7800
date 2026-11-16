#pragma once
#include "BiosStore.hpp"
#include "Cartridge.hpp"
#include "Hardware.hpp"
#include <array>
#include <cstdint>
namespace cipher7800 {
// Incomplete 7800 address decoder: enough for early bring-up tests and API wiring.
// Not yet suitable for cycle-accurate CPU execution or mapper emulation.
class MemoryBus {
public:
    MemoryBus(std::array<uint8_t,4096>& ram,Tia& tia,Maria& maria,Riot6532& riot,
              const BiosStore& bios,Cartridge& cartridge)
        : ram_(ram),tia_(tia),maria_(maria),riot_(riot),bios_(bios),cartridge_(cartridge) {}
    void reset() { biosOverlay_=true; control_=0; controlLocked_=false; slowHalfCycles_=0; slowRemainder_=0; }
    void beginCpuInstruction() const { slowHalfCycles_=0; }
    unsigned consumeSlowCycles() const {
        const unsigned halves=slowHalfCycles_+slowRemainder_;
        slowRemainder_=halves%2u; slowHalfCycles_=0;
        return halves/2u;
    }
    void disableBiosOverlay() {biosOverlay_=false;}
    bool biosOverlay() const {return biosOverlay_;}
    uint8_t inptctrl() const {return control_;}
    uint8_t read(uint16_t address) const;
    void write(uint16_t address,uint8_t value);
private:
    std::array<uint8_t,4096>& ram_;
    Tia& tia_;
    Maria& maria_;
    Riot6532& riot_;
    const BiosStore& bios_;
    Cartridge& cartridge_;
    bool biosOverlay_=true;
    uint8_t control_=0;
    bool controlLocked_=false;
    mutable unsigned slowHalfCycles_=0;
    mutable unsigned slowRemainder_=0;
};
}
