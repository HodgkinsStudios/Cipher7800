#include "Ym2151.hpp"
#include <algorithm>
#include <array>
#include <limits>
// Upstream headers intentionally provide no-op virtual default callbacks.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
#include "ymfm/src/ymfm_opm.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
namespace cipher7800 {
struct Ym2151::Impl final : ymfm::ymfm_interface {
    static constexpr uint64_t Never=std::numeric_limits<uint64_t>::max();
    static constexpr uint64_t SamplePeriod=64; // 32 operators, prescale 2
    uint64_t now=0,busyEnd=0,nextSample=SamplePeriod,sampleCount=0;
    std::array<uint64_t,2> deadline{{Never,Never}};
    bool irq=false;
    ymfm::ym2151::output_data output{};
    ymfm::ym2151 chip;
    Impl():chip(*this){chip.reset();output.clear();}
    void ymfm_set_timer(uint32_t n,int32_t duration) override {
        deadline[n]=duration<0?Never:now+uint32_t(duration);
    }
    void ymfm_set_busy_end(uint32_t clocks) override {busyEnd=now+clocks;}
    bool ymfm_is_busy() override {return now<busyEnd;}
    void ymfm_update_irq(bool asserted) override {irq=asserted;}
    void advance(unsigned clocks){
        const uint64_t target=now+clocks;
        while(true){
            const uint64_t next=std::min({deadline[0],deadline[1],nextSample});
            if(next>target)break;
            now=next;
            // A timer callback can immediately schedule its next expiration.
            // Consume its old deadline first; don't accidentally erase reload.
            for(unsigned n=0;n<2;++n){
                if(deadline[n]==now){deadline[n]=Never;m_engine->engine_timer_expired(n);}
            }
            if(nextSample==now){chip.generate(&output);nextSample+=SamplePeriod;++sampleCount;}
        }
        now=target;
    }
};
Ym2151::Ym2151()=default;
Ym2151::~Ym2151()=default;
// Recreate the chip, including its internal free-running timer-B divider,
// instead of merely resetting register state while retaining old phase.
void Ym2151::reset(bool present){if(present)impl_=std::make_unique<Impl>();else impl_.reset();}
void Ym2151::tick(unsigned clocks){if(impl_)impl_->advance(clocks);}
uint8_t Ym2151::read(unsigned port)const{return impl_?impl_->chip.read(port&1u):0xff;}
void Ym2151::write(unsigned port,uint8_t data){if(impl_)impl_->chip.write(port&1u,data);}
bool Ym2151::irqActive()const{return impl_&&impl_->irq;}
int32_t Ym2151::left()const{return impl_?impl_->output.data[0]:0;}
int32_t Ym2151::right()const{return impl_?impl_->output.data[1]:0;}
uint64_t Ym2151::clocks()const{return impl_?impl_->now:0;}
uint64_t Ym2151::samples()const{return impl_?impl_->sampleCount:0;}
}
