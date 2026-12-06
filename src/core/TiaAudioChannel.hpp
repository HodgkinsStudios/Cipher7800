#pragma once
#include <cstdint>
namespace cipher7800 {
// Digital noise-tone circuit: one 5-stage and one 4-stage shift register.
// Based on the gate equations documented in jigo2600/doc/TIA_Sound.md,
// not a separate oscillator for each AUDC mode. A tick is one divided
// audio-clock opportunity; the two physical phases are collapsed here.
class TiaAudioChannel {
public:
    void reset(){divider_=0;noise_=31;pulse_=15;}
    void tick(uint8_t frequency,uint8_t control){
        // Compare the running five-bit divider against the live AUDF latch.
        // A write behind the current count waits for wrap, not an old reload.
        if(divider_!=(frequency&31u)){divider_=uint8_t((divider_+1)&31u);return;}
        divider_=0;
        const unsigned mode=control&15u, selector=mode&3u;
        const unsigned n=noise_, p=pulse_;
        const bool noiseOut=(n&16u)!=0, pulseOut=(p&8u)!=0;
        const bool noiseIn=mode==0 || (noiseOut != (selector?bool(n&4u):pulseOut)) ||
            (n==0 && (selector!=0 || p==0));
        // Low AUDC bits select the enable for the four-stage register.
        const bool pulseEnable=selector<2 || (selector==2 && (n&15u)==8u) || (selector==3 && noiseOut);
        bool pulseIn=false;
        if(mode==0) pulseIn=true;
        else switch(mode>>2){
            case 0:pulseIn=(bool(p&4u)!=pulseOut)||p==0;break;
            case 1:pulseIn=!(p&1u);break;
            case 2:pulseIn=noiseOut;break;
            case 3:pulseIn=!(p&4u)||(p&7u)==5u;break;
        }
        noise_=uint8_t(((n<<1)&31u)|unsigned(noiseIn));
        if(pulseEnable)pulse_=uint8_t(((p<<1)&15u)|unsigned(pulseIn));
    }
    bool output()const{return (pulse_&8u)!=0;}
    uint8_t divider()const{return divider_;}
    uint16_t state()const{return uint16_t(noise_|(pulse_<<5));}
private:
    uint8_t divider_=0,noise_=31,pulse_=15;
};
}
