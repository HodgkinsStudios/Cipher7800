#pragma once
#include <array>
#include <cstdint>
namespace cipher7800 {
// Early POKEY digital core for cartridge audio. Serial input, analog potentiometer
// charging, cycle-exact joined timers and analog filtering are NOT yet emulated.
// 7800 cartridge POKEY /IRQ and serial pins are not connected to SALLY.
class Pokey {
public:
    void reset();
    void write(uint8_t index,uint8_t value);
    uint8_t read(uint8_t index) const;
    void tick(unsigned cpuClocks);
    int mixedAmplitude() const;
private:
    std::array<uint8_t,4> audf_{{0,0,0,0}}, audc_{{0,0,0,0}};
    std::array<uint32_t,4> counters_{{1,1,1,1}};
    std::array<bool,4> outputs_{{false,false,false,false}};
    // Channel 3/4 timer clocks sample the raw output of channel 1/2.
    // XOR/difference against these samples produces digital high-pass audio.
    std::array<bool,2> highpassLatch_{{false,false}};
    uint8_t audctl_=0,irqen_=0,skctl_=0;
    uint32_t poly17_=0x1ffff;
    uint16_t poly9_=0x1ff;
    uint8_t poly5_=0x1f,poly4_=0x0f;
    uint32_t prescale_=0;
    uint32_t interval(unsigned channel) const;
    void clockChannel(unsigned channel);
};
}
