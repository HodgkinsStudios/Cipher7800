#pragma once
#include <array>
#include <cstdint>
namespace cipher7800 {
// POKEY digital core for cartridge audio. Analog potentiometer charging,
// physical sub-cycle timer edges and analog filtering are NOT yet emulated.
// Cartridge IRQ wiring is board-dependent; the bus uses explicit A78 v4 flags.
// Serial pins default disconnected; explicit internal pin drivers permit board models.
class Pokey {
public:
    void reset();
    void write(uint8_t index,uint8_t value);
    uint8_t read(uint8_t index) const;
    void tick(unsigned cpuClocks);
    // Sample the beginning or midpoint of the next master-clock interval.
    int mixedAmplitude(bool midpoint=false) const;
    bool hasMidpointEvent() const {return highpassReady_[0]||highpassReady_[1];}
    bool irqActive()const{return (irqStatusPending()&irqen_)!=0;}
    // Digital 8N1 serial data before the two-tone pin mux.
    bool serialDataBit() const {return !(skctl_&0x80u)&&serialPinBit_;}
    bool serialOutputPin() const {return (skctl_&8u)?twoTonePin_:serialDataBit();}
    // Digital board-facing pin inputs at master-clock boundaries. Current
    // 7800 cartridge boards do not drive these pins.
    void setSerialInputPin(bool high);
    void setSerialClockPin(bool high);
private:
    std::array<uint8_t,4> audf_{{0,0,0,0}}, audc_{{0,0,0,0}};
    // AUDF is sampled before the timer IRQ becomes visible. Keep the two
    // prior master-clock samples for the separate reload pipeline.
    std::array<uint8_t,4> previousAudf_{}, earlierAudf_{};
    unsigned audfSampleCount_=0;
    // Remaining ticks in each physical counter's selected clock domain.
    std::array<uint32_t,4> counters_{{1,1,1,1}};
    std::array<unsigned,2> pendingHigh_{{0,0}};
    unsigned divider64_=24, divider15_=83, stimerDelay_=0;
    std::array<bool,4> outputs_{{false,false,false,false}};
    // Channel 3/4 timer clocks sample the raw output of channel 1/2.
    // XOR against these samples produces digital high-pass audio.
    std::array<bool,2> highpassLatch_{{true,true}};
    // High timer captures the low output; the XOR update arrives 1.5
    // master clocks later. New event -> ready next clock -> apply at midpoint.
    std::array<bool,2> highpassPending_{},highpassReady_{};
    std::array<bool,2> highpassCaptured_{},highpassReadyValue_{};
    uint8_t audctl_=0,irqen_=0,irqPending_=0,skctl_=3;
    uint8_t serialHolding_=0;
    uint16_t serialShift_=0;
    unsigned serialBitsLeft_=0;
    bool serialQueued_=false,serialClockHigh_=false;
    // The last shifted data bit is independent of shifter busy/idle state.
    bool serialPinBit_=true;
    uint8_t irqStatusPending() const {return uint8_t(irqPending_|(serialBitsLeft_==0?8u:0u));}
    void clockSerialOutput();
    uint8_t serialInputByte_=0xff,serialInputShift_=0,serialErrors_=0;
    unsigned serialInputBits_=0; // 0 idle; 1 start sampled; 9 await stop
    bool serialInputHigh_=true,externalClockHigh_=true;
    bool serialInputClockHigh_=false,serialAsyncRunning_=false;
    void clockSerialInput();
    // One bit per pending master-clock delay; simultaneous triggers coalesce.
    unsigned twoToneReloads_=0;
    bool twoTonePin_=false;
    // 7800 has no connected paddle inputs on cartridge POKEY. Model
    // the digital timeout of the shared scan counter, not analog charge.
    uint8_t potCount_=0xff;
    bool potScanning_=false, potScanStarted_=false;
    uint32_t poly17_=0x1ffff;
    uint16_t poly9_=0x1ff;
    uint8_t poly5_=0x1f,poly4_=0x0f;
    // Audio channel taps are delayed by one master clock per channel.
    // Preserve the channel-one phase and independent RANDOM generators.
    uint8_t noise4_=0xf,noise5_=0xf,noise9_=0xf,noise17_=0xf;
    bool fast(unsigned pair) const;
    bool joined(unsigned pair) const;
    void reloadPair(unsigned pair);
    void reloadPair(unsigned pair,const std::array<uint8_t,4>& divisors);
    void timerEvent(unsigned channel);
    void clockChannel(unsigned channel);
};
}
