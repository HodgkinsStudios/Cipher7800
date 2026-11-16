#include "Pokey.hpp"
#include <algorithm>
namespace cipher7800 {
void Pokey::reset(){
    audf_.fill(0);audc_.fill(0);counters_.fill(1);outputs_.fill(false);highpassLatch_.fill(false);
    audctl_=irqen_=skctl_=0;poly17_=0x1ffff;poly9_=0x1ff;
    poly5_=0x1f;poly4_=0xf;prescale_=0;
}
uint32_t Pokey::interval(unsigned ch) const {
    if(ch>=4u)return 28u;
    const unsigned baseClock=(audctl_&1u)?114u:28u;
    const bool fast=(ch==0u && (audctl_&0x40u)) ||
                    (ch==2u && (audctl_&0x20u));
    const bool joined=(ch==1u && (audctl_&0x10u)) ||
                      (ch==3u && (audctl_&0x08u));
    const bool joinedFast=joined &&
            ((ch==1u && (audctl_&0x40u)) || (ch==3u && (audctl_&0x20u)));
    if(joined){
        const uint32_t frequency=(uint32_t(audf_[ch])<<8)|audf_[ch-1u];
        // For joined 16-bit dividers, the fast 1.79MHz path has a seven
        // clock phase offset; the divided 64/15kHz path uses +1.
        return joinedFast ? frequency+7u : (frequency+1u)*baseClock;
    }
    // POKEY's fast unjoined divider has an additional four-clock offset.
    return fast ? uint32_t(audf_[ch])+4u :
                  (uint32_t(audf_[ch])+1u)*baseClock;
}
void Pokey::clockChannel(unsigned ch){
    // AUDC[7] gates updates through poly5. AUDC[5] selects a pure
    // divider toggle; otherwise AUDC[6] chooses poly4 vs the shared
    // long-period noise source (17/9 bit selected by AUDCTL[7]).
    // The shared LFSRs advance at the machine clock, not at each channel's
    // variable divider frequency. More detailed edge and HPF timing is TODO.
    const uint8_t mode=audc_[ch];
    if(!(mode&0x80u) && !(poly5_&1u))return;
    if(mode&0x20u){outputs_[ch]=!outputs_[ch];return;}
    if(mode&0x40u)outputs_[ch]=(poly4_&1u)!=0;
    else outputs_[ch]=((audctl_&0x80u)?(poly9_&1u):(poly17_&1u))!=0;
}
void Pokey::tick(unsigned cpuClocks){
    for(unsigned n=0;n<cpuClocks;++n){
        poly17_=(poly17_>>1)|((((poly17_ ^ (poly17_>>5))&1u))<<16);
        poly9_=uint16_t((poly9_>>1)|(((poly9_^(poly9_>>4))&1u)<<8));
        poly5_=uint8_t((poly5_>>1)|(((poly5_^(poly5_>>2))&1u)<<4));
        poly4_=uint8_t((poly4_>>1)|(((poly4_^(poly4_>>1))&1u)<<3));
        for(unsigned ch=0;ch<4;++ch){
            if(--counters_[ch]==0){
                clockChannel(ch);
                counters_[ch]=std::max(1u,interval(ch));
                // AUDCTL[2]: channel 3 timer clocks the channel 1
                // sample-and-hold filter. AUDCTL[1] pairs 4 -> 2.
                // This models the digital edge/latch stage; analog output
                // filtering and oscillator phase accuracy remain incomplete.
                if(ch==2u)highpassLatch_[0]=outputs_[0];
                if(ch==3u)highpassLatch_[1]=outputs_[1];
            }
        }
        ++prescale_;
    }
}
void Pokey::write(uint8_t index,uint8_t value){
    const unsigned r=index&15u;
    if(r<8u){if(r&1u)audc_[r>>1]=value;else audf_[r>>1]=value;}
    else if(r==8u)audctl_=value;
    else if(r==9u)counters_.fill(1); // STIMER
    else if(r==14u)irqen_=value; // IRQ pin not connected on 7800
    else if(r==15u)skctl_=value;
}
uint8_t Pokey::read(uint8_t index)const{
    switch(index&15u){
        case 8:return 0xff; // ALLPOT: unconnected input pullups
        case 9:return 0xff; // No keyboard matrix on 7800 cartridge
        case 10:return (audctl_&0x80u)?uint8_t(poly9_>>1):uint8_t(poly17_>>9); // upper RNG bits, AUDCTL[7] selects 9/17-bit source
        case 13:return 0xff; // serial input not connected
        case 14:return 0xff; // inactive IRQST; IRQ output unconnected
        case 15:return 0xff; // default SKSTAT no error/status asserted
        default:return 0xff; // POT inputs unconnected (not fake write mirrors)
    }
}
int Pokey::mixedAmplitude()const{
    int sum=0;
    for(unsigned ch=0;ch<4;++ch){
        const uint8_t v=audc_[ch]&15u;
        if(audc_[ch]&0x10u)sum+=int(v); // volume-only mode
        else if(ch==0u && (audctl_&0x04u))
            sum+=int(v)*(int(outputs_[0])-int(highpassLatch_[0]));
        else if(ch==1u && (audctl_&0x02u))
            sum+=int(v)*(int(outputs_[1])-int(highpassLatch_[1]));
        else sum+=int(v)*(outputs_[ch]?1:-1);
    }
    return sum;
}
}
