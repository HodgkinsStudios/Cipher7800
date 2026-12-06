#pragma once
#include <array>
#include <cmath>
#include <cstdint>
namespace cipher7800 {
// Causal polyphase anti-aliasing FIR for OPM's 64-master-clock sample
// stream. The output is delayed by 32 source samples (roughly 0.57 ms),
// so no ungenerated chip sample is required. Native sample phase is
// derived from the oscillator and the fractional host sample deadline,
// rather than repeatedly rounding a floating-point rate ratio.
class FmResampler {
public:
    static constexpr unsigned Taps=64, Phases=256, History=Taps+1;
    void reset(){history_.fill(0);head_=0;}
    void push(int32_t value){head_=(head_+1)%History;history_[head_]=value;}
    int32_t sample(unsigned masterPhase,uint64_t hostOvershoot,uint32_t hostRate)const{
        // CPU advances in slots of two YM oscillator clocks. The host
        // deadline may fall just before the source sample generated in
        // this slot; select the prior native sample when needed.
        if(!hostRate)return 0;
        const int64_t period=int64_t(64)*hostRate;
        int64_t numerator=int64_t(masterPhase)*hostRate-int64_t(2*hostOvershoot);
        unsigned back=0;
        if(numerator<0){numerator+=period;back=1;}
        if(numerator<0||numerator>=period)return 0;
        const auto& weights=coefficients()[unsigned(numerator*Phases/period)];
        int64_t total=0;
        unsigned index=(head_+History-back)%History;
        for(unsigned i=0;i<Taps;++i){total+=int64_t(history_[index])*weights[i];index=index?index-1:History-1;}
        // Symmetric rounding for negative PCM; exactly unity DC gain.
        return int32_t(total>=0?(total+Scale/2)/Scale:-((-total+Scale/2)/Scale));
    }
private:
    static constexpr int32_t Scale=1<<20;
    using Table=std::array<std::array<int32_t,Taps>,Phases>;
    static const Table& coefficients(){
        // Shared read-only table; no per-instance floating-point synthesis.
        // Blackman window with 0.36 cycles/input-sample cutoff (~20 kHz)
        // suppresses energy above 48 kHz output Nyquist in both regions.
        static const Table table=[](){
            constexpr double pi=3.1415926535897932384626433832795, cutoff=0.36;
            Table result{};
            for(unsigned p=0;p<Phases;++p){
                std::array<double,Taps> f{};double sum=0;
                const double phase=double(p)/Phases;
                for(unsigned i=0;i<Taps;++i){
                    const double x=double(i)+phase-Taps/2;
                    const double sinc=std::abs(x)<1e-12?2*cutoff:std::sin(2*pi*cutoff*x)/(pi*x);
                    const double window=0.42+0.5*std::cos(pi*x/(Taps/2))+0.08*std::cos(2*pi*x/(Taps/2));
                    sum+=(f[i]=sinc*window);
                }
                int32_t quantized=0;
                for(unsigned i=0;i<Taps;++i)quantized+=(result[p][i]=int32_t(std::lround(f[i]*Scale/sum)));
                result[p][Taps/2]+=Scale-quantized;
            }
            return result;
        }();
        return table;
    }
    std::array<int32_t,History> history_{};
    unsigned head_=0;
};
}
