#pragma once
#include "FmResampler.hpp"
#include "TiaAudioChannel.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cipher7800 {
class Pokey;
class Ym2151;

// The hardware units are deliberately stateful interfaces, NOT accuracy claims.
class MemoryBus;
struct Cpu6502C {
    uint16_t pc = 0;
    uint8_t a = 0, x = 0, y = 0, sp = 0xfd, status = 0x24;
    uint64_t cycles = 0;
    bool halted = false;
    uint8_t illegalOpcode = 0;
    bool irqLine = false, nmiPending = false;
    bool irqDefer = false; // NMOS I-flag transition, retained for diagnostics.
    bool irqPollValid=false, irqSampled=false;
    uint8_t irqSampledSources=0; // source at the actual poll, for diagnostics
    bool irqRequested()const{return irqPollValid?irqSampled:(irqLine&&!(status&4u)&&!irqDefer);}
    void reset(uint16_t resetVector);
    unsigned step(MemoryBus& bus);
    static unsigned officialOpcodesImplemented();
};

struct MariaScanlineRecord {
    uint16_t displayList = 0, mapBase = 0;
    uint16_t headers = 0, directBytes = 0, mapBytes = 0, characterBytes = 0;
    uint16_t occupiedPixels = 0;
    // CP09: instrumentation only, not emulated hardware state.
    uint16_t dllEntryAddress = 0, displayListEnd = 0;
    uint16_t zeroGraphicsBytes = 0, nonzeroGraphicsBytes = 0, holeGraphicsBytes = 0;
    uint8_t stopReason = 0; // 0=no DMA, 1=null header, 2=budget, 3=96-header guard
    bool beganNewZone = false;
    uint8_t zoneOffset = 0, zoneFlags = 0, ctrl = 0;
    bool dmaEnabled = false;
    uint32_t dmaClocks = 0;
};

struct Maria {
    static constexpr int Width = 320;
    static constexpr unsigned LineWords = 160;
    static constexpr int Height = 240; // current frontend backing surface
    std::array<uint32_t, Width * Height> framebuffer{};
    bool pal = false; // PAL blanking starts at raster 308; stable 240-row safe-area viewport.
    unsigned firstDisplayRaster() const {return pal?42u:17u;}
    unsigned lastActiveRaster() const {return pal?308u:258u;}
    std::array<uint8_t, 0x20> registers{};
    void reset();
    void clearFrame();
    void startFrame();
    // At raster 15, latch the DLL. Beginning at raster 16, display
    // the previously prepared line while fetching graphics into the other bank.
    void beginRaster(unsigned raster);
    unsigned prepareRaster(const MemoryBus& bus, unsigned raster, unsigned startDelayClocks=0);
    void displayUntil(unsigned raster, unsigned mariaClocks, bool enabled);
    void setVblank(bool blank) { vblank = blank; }
    bool consumeWsync() { bool result = wsync; wsync = false; return result; }
    bool dmaEnabled() const { return (registers[0x1c] & 0x60) == 0x40; }
    bool vblank = true;
    bool wsync = false;
    bool dliPending = false;
    uint64_t dmaMariaCycles = 0;
    uint64_t zoneLoads = 0;
    uint64_t dliSignals = 0;
    uint64_t clippedGraphicsBytes = 0;
    // Captured from the last completed frame; each entry describes the
    // DMA that prepared the framebuffer line of the same index.
    std::array<MariaScanlineRecord, Height> scanlineTrace{};
private:
    // Physical MARIA line RAM: 160 five-bit words, two banks. 0xff is
    // unwritten/transparent; word bits P2,P1,P0,G1,G0 are preserved.
    using Scanline = std::array<uint8_t, LineWords>;
    std::array<Scanline,2> lineRam{};
    unsigned showBank = 0;
    uint16_t dllCursor = 0, currentList = 0;
    bool dllLatched = false;
    bool dmaStartedThisFrame = false;
    bool newZone = false;
    uint16_t zoneEntry = 0;
    void loadZone(const MemoryBus& bus);
    int zoneRemaining = -1;
    uint8_t zoneFlags = 0;
    bool writeMode = false;
    unsigned dmaPrepare(const MemoryBus& bus, unsigned raster, unsigned startDelayClocks);
    unsigned displayedPixels = 0;
    static uint32_t color(uint8_t code, bool grayscale);
};

struct Tia {
    // On the TIA the 0x08-0x0D addresses have different functions on
    // reads (INPT0..INPT5) and writes (PF/reflect/motion registers).
    // Their input pins must never be corrupted by write-only register accesses.
    std::array<uint8_t, 6> inputPins{};
    std::array<bool, 2> triggerLatchedLow{};
    void setTriggerPin(unsigned player, uint8_t value);
    static constexpr uint64_t PaddleFull = uint64_t(1) << 32;
    std::array<bool,2> paddleConnected{};
    std::array<uint16_t,4> paddlePosition{};
    std::array<uint64_t,4> paddleCharge{};
    static unsigned paddleClocks(uint16_t position) {
        return 114u + unsigned((uint64_t(position)*25764u + 32767u)/65535u);
    }
    void setPaddles(unsigned port,bool connected,uint16_t first,uint16_t second);
    void tickPaddles(unsigned clocks);
    uint8_t paddlePin(unsigned index) const {
        return paddleConnected[index/2] && !(registers[1]&0x80u) && paddleCharge[index]>=PaddleFull ? 0x80u : 0u;
    }
    std::array<uint8_t, 0x40> registers{}; // six write address pins in 2600 mode
    void reset();
    bool wsync = false;
    uint8_t read(uint16_t address) const;
    void write(uint16_t address, uint8_t value);
};

struct ConsoleInputs;
struct Riot6532 {
    std::array<uint8_t, 0x80> registers{};
    std::array<uint8_t, 0x80> ram{};
    uint32_t timerTicks = 0;
    uint8_t timerValue = 0;
    uint8_t portAInputs = 0xff, portBInputs = 0xff;
    uint8_t portAOutput = 0, portBOutput = 0;
    uint8_t portADirection = 0, portBDirection = 0;
    bool timerIrqEnabled = false;
    bool pa7IrqEnabled = false;
    bool pa7PositiveEdge = false;
    bool pa7Flag = false;
    bool pa7Level = true;
    bool irqActive() const { return (timerUnderflow && timerIrqEnabled) || (pa7Flag && pa7IrqEnabled); }
    void observePa7();
    uint16_t timerDivisor = 1;
    uint16_t timerPrescale = 1; // original programmed divider, restored after INTIM acknowledge
    uint32_t timerAccumulator = 0;
    bool timerUnderflow = false;
    bool timerJustUnderflowed = false; // same-phi2 timer read/write does not clear IRQ
    void reset();
    void tick(unsigned cpuCycles);
    void setInputs(const ConsoleInputs& inputs);
    void setDifficultySwitches(uint8_t advancedMask){portBInputs=uint8_t((portBInputs&0x3fu)|((advancedMask&3u)<<6));}
    uint8_t read(uint16_t address);
    uint8_t peek(uint16_t address) const;
    void write(uint16_t address, uint8_t value);
};

struct AudioPipeline {
    bool muted = false;
    static constexpr size_t QueueSize=16384;
    uint32_t sampleRate = 48000;
    uint32_t cpuClock = 1789773;
    uint64_t clockFraction = 0;
    unsigned tiaDivider = 0;
    std::array<TiaAudioChannel,2> tiaChannels{};
    int64_t tiaArea=0;
    int64_t pokeyArea=0; // doubled time units for exact half-clock integration
    FmResampler fmResampler;
    uint64_t fmLastSample=0;
    int64_t covoxArea=0;
    std::array<int16_t,QueueSize> queue{};
    size_t readPos = 0, writePos = 0, count = 0;
    void reset();
    void advance(unsigned cpuClocks,const Tia& tia,Pokey* pokey=nullptr,Pokey* extraPokey=nullptr,Ym2151* ym=nullptr,Pokey* expansionPokey=nullptr,Ym2151* expansionYm=nullptr,int covox=0);
    size_t available() const{return count;}
    size_t readSamples(int16_t* dst,size_t capacity);
    // Digital TIA feedback model; physical analog mix and phase timing remain unverified.
};

struct VideoTiming {
    uint64_t frames = 0;
    uint16_t scanline = 0;
    bool pal = false;
    void reset();
    // Future: exact NTSC/PAL scheduling, WSYNC and MARIA DMA contention.
};

struct ConsoleInputs {
    std::array<bool, 15> pressed{};
    void reset() { pressed.fill(false); }
};

} // namespace cipher7800
