#pragma once
#include <cstdint>
#include <memory>
namespace cipher7800 {
// Host-side timing adapter for the unmodified BSD ymfm OPM core.
// Time is in oscillator clocks, not executed CPU instructions; audio and
// timers advance while SALLY is stopped by MARIA or WSYNC as well.
class Ym2151 {
public:
    Ym2151();
    ~Ym2151();
    Ym2151(const Ym2151&)=delete;
    Ym2151& operator=(const Ym2151&)=delete;
    void reset(bool present);
    bool present() const { return bool(impl_); }
    void tick(unsigned masterClocks);
    uint8_t read(unsigned port) const;
    void write(unsigned port,uint8_t data);
    bool irqActive() const;
    int32_t left() const;
    int32_t right() const;
    int32_t mono() const {return (left()+right())/2;}
    uint64_t clocks() const;
    uint64_t samples() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
