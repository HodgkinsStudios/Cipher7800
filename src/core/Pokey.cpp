#include "Pokey.hpp"
#include <algorithm>
namespace cipher7800 {
void Pokey::reset(){
    audf_.fill(0);audc_.fill(0);previousAudf_.fill(0);earlierAudf_.fill(0);audfSampleCount_=0;counters_.fill(1);outputs_.fill(false);highpassLatch_.fill(true);highpassPending_.fill(false);highpassReady_.fill(false);highpassCaptured_.fill(false);highpassReadyValue_.fill(false);
    // Cartridge POKEY has no dedicated reset pin. Choose a deterministic
    // operational power-on state; software can explicitly enter SKCTL init.
    audctl_=irqen_=irqPending_=0;skctl_=3;poly17_=0x1ffff;poly9_=0x1ff;
    poly5_=0x1f;poly4_=0xf;noise4_=noise5_=noise9_=noise17_=0xf;
    pendingHigh_.fill(0);divider64_=24;divider15_=83;stimerDelay_=0;
    potCount_=0xff;potScanning_=potScanStarted_=false;
    serialHolding_=0;serialShift_=0;serialBitsLeft_=0;serialQueued_=serialClockHigh_=false;
    twoToneReloads_=0;twoTonePin_=false;serialPinBit_=true;
    serialInputByte_=0xff;serialInputShift_=serialErrors_=0;serialInputBits_=0;
    serialInputHigh_=externalClockHigh_=true;serialInputClockHigh_=serialAsyncRunning_=false;
}
bool Pokey::fast(unsigned pair)const{return (audctl_&(pair?0x20u:0x40u))!=0;}
bool Pokey::joined(unsigned pair)const{return (audctl_&(pair?0x08u:0x10u))!=0;}
void Pokey::reloadPair(unsigned pair){reloadPair(pair,audf_);}
void Pokey::reloadPair(unsigned pair,const std::array<uint8_t,4>& divisors){
    const unsigned low=pair*2u;
    counters_[low]=unsigned(divisors[low])+(fast(pair)?4u:1u);
    counters_[low+1u]=unsigned(divisors[low+1u])+1u;
    pendingHigh_[pair]=0;
}
void Pokey::clockSerialOutput(){
    // Rising edge advances the active 8N1 frame, then transfers a queued
    // byte immediately if the stop bit finished. Ready is a latched IRQ;
    // output-complete is the live idle level, independent of IRQEN.
    if(serialBitsLeft_){serialShift_>>=1;--serialBitsLeft_;}
    if(!serialBitsLeft_&&serialQueued_){
        serialShift_=uint16_t(0x200u|(unsigned(serialHolding_)<<1));
        serialBitsLeft_=10;serialQueued_=false;irqPending_|=uint8_t(irqen_&0x10u);
    }
    if(serialBitsLeft_)serialPinBit_=(serialShift_&1u)!=0;
}
void Pokey::setSerialInputPin(bool high){
    const bool falling=serialInputHigh_&&!high;
    serialInputHigh_=high;
    if(falling&&(skctl_&3u)&&(skctl_&0x10u)&&!serialAsyncRunning_){
        // Release the stopped pair on the leading start edge. Preset the
        // divide-by-two clock so the first timer 4 tick samples the start.
        serialAsyncRunning_=true;serialInputClockHigh_=true;
        serialInputBits_=0;reloadPair(1);
        const unsigned mode=(skctl_>>4)&7u;
        if(mode==3u||mode==5u)serialClockHigh_=true;
    }
}
void Pokey::setSerialClockPin(bool high){
    const bool changed=externalClockHigh_!=high;
    externalClockHigh_=high;
    if(!changed||!(skctl_&3u))return;
    const unsigned mode=(skctl_>>4)&7u;
    // In external-clock modes the physical falling edge receives and
    // rising edge transmits. Ignore externally driven edges in output mode.
    if(!high&&(mode==0u||mode==4u))clockSerialInput();
    if(high&&(mode==0u||mode==1u))clockSerialOutput();
}
void Pokey::clockSerialInput(){
    if(!serialInputBits_){
        if(!serialInputHigh_){serialInputBits_=1;serialInputShift_=0;}
        else serialAsyncRunning_=false; // false start sampled high
        return;
    }
    if(serialInputBits_<=8u){
        if(serialInputHigh_)serialInputShift_|=uint8_t(1u<<(serialInputBits_-1u));
        ++serialInputBits_;return;
    }
    // The stop sample commits even an erroneous frame. IRQ pending, not
    // a SERIN read, determines whether this arrival overruns the last.
    serialInputByte_=serialInputShift_;
    if(!serialInputHigh_)serialErrors_|=0x80u;
    if(irqPending_&0x20u)serialErrors_|=0x20u;
    irqPending_|=uint8_t(irqen_&0x20u);
    serialInputBits_=0;serialAsyncRunning_=false;
}
void Pokey::timerEvent(unsigned ch){
    const uint8_t irqBit=ch==0u?1u:ch==1u?2u:ch==3u?4u:0u;
    irqPending_|=uint8_t(irqBit&irqen_);
    clockChannel(ch);
    // Timer 2 always contributes; timer 1 only contributes for a mark.
    // Resync is delayed two master clocks relative to this timer event.
    if((skctl_&8u)&&(skctl_&3u)&&(ch==1u||(ch==0u&&serialDataBit()))){
        if(!(twoToneReloads_&2u))twoTonePin_=!twoTonePin_;
        twoToneReloads_|=2u;
    }
    const unsigned mode=(skctl_>>4)&7u;
    // Internal clock modes use timer 4 for reception, timer 4 or 2 for
    // transmission. The input shifter clocks on the falling phase.
    if((skctl_&3u)&&ch==3u&&mode!=0u&&mode!=4u){
        serialInputClockHigh_=!serialInputClockHigh_;
        if(!serialInputClockHigh_)clockSerialInput();
    }
    if((skctl_&3u)&&((mode>=6u&&ch==1u)||(mode>=2u&&mode<6u&&ch==3u))){
        serialClockHigh_=!serialClockHigh_;if(serialClockHigh_)clockSerialOutput();
    }
    if(ch>=2u && (audctl_&(4u>>(ch-2u)))){
        const unsigned low=ch-2u;
        highpassCaptured_[low]=outputs_[low];highpassPending_[low]=true;
    }
}
void Pokey::clockChannel(unsigned ch){
    // AUDC[7] gates updates through poly5. AUDC[5] selects a pure
    // divider toggle; otherwise AUDC[6] chooses poly4 vs the shared
    // long-period noise source (17/9 bit selected by AUDCTL[7]).
    // The shared LFSRs advance at the machine clock, not at each channel's
    // variable divider frequency. More detailed edge and HPF timing is TODO.
    const uint8_t mode=audc_[ch];
    if(!(mode&0x80u) && !((noise5_>>ch)&1u))return;
    if(mode&0x20u){outputs_[ch]=!outputs_[ch];return;}
    if(mode&0x40u)outputs_[ch]=((noise4_>>ch)&1u)!=0;
    else outputs_[ch]=(((audctl_&0x80u)?noise9_:noise17_)>>ch)&1u;
}
void Pokey::tick(unsigned cpuClocks){
    for(unsigned n=0;n<cpuClocks;++n){
        // A ready HPF sample takes effect halfway through this interval.
        // AudioPipeline integrates that midpoint; integer clock callers see
        // the settled latch at the end of tick. Promote newly captured data.
        for(unsigned ch=0;ch<2;++ch){
            if(highpassReady_[ch])highpassLatch_[ch]=highpassReadyValue_[ch];
            highpassReady_[ch]=highpassPending_[ch];
            highpassReadyValue_[ch]=highpassCaptured_[ch];
            highpassPending_[ch]=false;
        }
        // At T+4 (STIMER), T+8 (fast 8-bit IRQ), or T+10 (two-tone
        // resync), the hardware already sampled AUDF on the prior clock.
        // The linked fast pair's reload precedes its high IRQ by two clocks.
        const auto reloadAudf=audfSampleCount_?previousAudf_:audf_;
        const auto linkedAudf=audfSampleCount_>1u?earlierAudf_:reloadAudf;
        earlierAudf_=previousAudf_;previousAudf_=audf_;
        if(audfSampleCount_<2u)++audfSampleCount_;
        const bool initializing=(skctl_&3u)==0;
        if(initializing){
            // Init forces a one into the long polynomial shift registers
            // each master clock; existing contents take time to shift out.
            poly17_=(poly17_>>1)|0x10000u;
            poly9_=uint16_t((poly9_>>1)|0x100u);
            poly5_=0x1f;poly4_=0xf;
        }else{
            poly17_=(poly17_>>1)|(((poly17_^(poly17_>>5))&1u)<<16);
            // Measured 511-clock RANDOM sequence: taps at positions 0,5.
            poly9_=uint16_t((poly9_>>1)|(((poly9_^(poly9_>>5))&1u)<<8));
            poly5_=uint8_t((poly5_>>1)|(((poly5_^(poly5_>>2))&1u)<<4));
            poly4_=uint8_t((poly4_>>1)|(((poly4_^(poly4_>>1))&1u)<<3));
        }
        // Audio receives staggered samples, not four simultaneous taps.
        // Retain separate histories for the selectable long generators;
        // the RANDOM register remains attached to the original LFSRs.
        noise4_=uint8_t((noise4_<<1)|(poly4_&1u));
        noise5_=uint8_t((noise5_<<1)|(poly5_&1u));
        noise9_=uint8_t((noise9_<<1)|(poly9_&1u));
        noise17_=uint8_t((noise17_<<1)|((poly17_>>1)&1u));
        // Both divided clocks run independently of STIMER. Their first
        // observable timer event after init release is at 24 / 83 clocks;
        // subsequent pulses are 28 / 114 clocks apart.
        bool pulse64=false,pulse15=false;
        if(initializing){divider64_=24;divider15_=83;}
        else{
            if(--divider64_==0){pulse64=true;divider64_=28;}
            if(--divider15_==0){pulse15=true;divider15_=114;}
        }
        // POTGO shares the 15 kHz clock in normal scan mode, and the
        // master clock in fast scan mode. All disconnected inputs time out.
        if(potScanning_ && ((skctl_&4u)||pulse15)){
            const unsigned limit=(skctl_&4u)?229u:228u;
            if(potCount_<limit)++potCount_;
            if(potCount_>=limit)potScanning_=false;
        }
        const bool pulse=(audctl_&1u)?pulse15:pulse64;
        const bool resync=(twoToneReloads_&1u)!=0;
        twoToneReloads_>>=1;
        if(stimerDelay_&&!--stimerDelay_){
            reloadPair(0,reloadAudf);reloadPair(1,reloadAudf);outputs_.fill(true);highpassLatch_.fill(true);highpassPending_.fill(false);highpassReady_.fill(false);
            continue; // reset itself is not a timer interrupt
        }
        for(unsigned pair=0;pair<2;++pair){
            const unsigned low=pair*2u,high=low+1u;
            if(pair==0u&&resync){if(fast(0)&&!joined(0))reloadPair(0,reloadAudf);else reloadPair(0);continue;}
            // Asynchronous receive holds timers 3/4 until the leading
            // start-bit edge, then freezes them after the stop sample.
            if(pair==1u&&(skctl_&0x10u)&&!serialAsyncRunning_)continue;
            // In a linked pair, the terminal low-byte underflow clocks
            // the high output three master clocks later, then reloads both.
            if(pendingHigh_[pair]){
                if(!--pendingHigh_[pair]){timerEvent(high);if(fast(pair))reloadPair(pair,linkedAudf);else reloadPair(pair);}
            }else if(fast(pair)||pulse){
                if(!--counters_[low]){
                    timerEvent(low);
                    if(joined(pair)){
                        if(!--counters_[high])pendingHigh_[pair]=3;
                        counters_[low]=256; // wrap, not AUDF reload until high underflows
                    }else counters_[low]=unsigned(fast(pair)?reloadAudf[low]:audf_[low])+(fast(pair)?4u:1u);
                }
            }
            if(!joined(pair)&&pulse&&!--counters_[high]){
                timerEvent(high);counters_[high]=unsigned(audf_[high])+1u;
            }
        }
    }
}
void Pokey::write(uint8_t index,uint8_t value){
    const unsigned r=index&15u;
    if(r<8u){if(r&1u)audc_[r>>1]=value;else {audf_[r>>1]=value;if(r>=4u&&(skctl_&0x10u)&&!serialAsyncRunning_)reloadPair(1);}}
    else if(r==8u){
        // Preserve elapsed divider phase. Clock-source changes are applied
        // immediately; the direct-path reload delay is represented in the
        // remaining count, not by an independent oscillator.
        const uint8_t old=audctl_;audctl_=value;
        for(unsigned ch=0;ch<2;++ch)if(!(audctl_&(4u>>ch))){
            highpassLatch_[ch]=true;highpassPending_[ch]=highpassReady_[ch]=false;
        }
        for(unsigned pair=0;pair<2;++pair){
            const unsigned low=pair*2u;
            const bool wasFast=(old&(pair?0x20u:0x40u))!=0;
            if(wasFast!=fast(pair))counters_[low]=fast(pair)?counters_[low]+3u:std::max(1u,counters_[low]>3u?counters_[low]-3u:1u);
            if((old^value)&(pair?0x08u:0x10u)){
                if(pendingHigh_[pair]){pendingHigh_[pair]=0;counters_[low]=unsigned(audf_[low])+(fast(pair)?4u:1u);}
                counters_[low+1u]=std::max(1u,counters_[low+1u]);
            }
        }
        if((skctl_&0x10u)&&!serialAsyncRunning_)reloadPair(1);
    }
    else if(r==9u)stimerDelay_=4; // STIMER strobe reaches counters four clocks later
    else if(r==10u)serialErrors_=0; // SKRES clears error latches, not SERIN/IRQ
    else if(r==11u){potCount_=0;potScanning_=potScanStarted_=true;} // POTGO strobe
    else if(r==13u){if(skctl_&3u){serialHolding_=value;serialQueued_=true;}} // SEROUT holding register
    else if(r==14u){irqen_=value;irqPending_&=value;} // clearing enable also acknowledges that source
    else if(r==15u){
        const uint8_t old=skctl_;skctl_=value;
        if((old^value)&0x10u){serialAsyncRunning_=false;serialInputBits_=0;reloadPair(1);}
        // Only mode 000 resets the serial clock flip-flop. Init instead
        // cancels the transmit state machine without changing the last data bit.
        if(!(value&0x70u))serialClockHigh_=serialInputClockHigh_=false;
        if(!(value&8u)||!(value&3u))twoToneReloads_=0;
        if(!(value&8u))twoTonePin_=false;
        if(!(value&3u)){serialBitsLeft_=0;serialQueued_=false;serialInputBits_=0;serialAsyncRunning_=false;}
    }
}
uint8_t Pokey::read(uint8_t index)const{
    if((index&15u)<8u)return potCount_;
    switch(index&15u){
        case 8:return !potScanStarted_||potScanning_?0xff:0x00; // ALLPOT: timeout valid
        case 9:return 0xff; // No keyboard matrix on 7800 cartridge
        case 10:return (audctl_&0x80u)?uint8_t(poly9_):uint8_t(poly17_>>1); // 17-bit tap phase is one clock ahead of the stored recurrence
        case 13:return serialInputByte_; // read does not acknowledge the IRQ
        case 14:return uint8_t(~irqStatusPending()); // active-low timer and serial IRQST
        case 15:return uint8_t(0xffu & ~serialErrors_ & (serialInputHigh_?0xffu:0xefu) & (serialInputBits_?0xfdu:0xffu));
        default:return 0xff; // unimplemented serial/unused registers
    }
}
int Pokey::mixedAmplitude(bool midpoint)const{
    int sum=0;
    for(unsigned ch=0;ch<4;++ch){
        const uint8_t v=audc_[ch]&15u;
        if(audc_[ch]&0x10u)sum+=int(v); // volume-only mode
        else {
            bool bit=outputs_[ch];
            // The lower channels always pass through XOR. With HPF off
            // the other input is held high, inverting the waveform.
            if(ch<2u)bit^=(audctl_&(4u>>ch))?
                (midpoint&&highpassReady_[ch]?highpassReadyValue_[ch]:highpassLatch_[ch]):true;
            // Translate digital levels to the existing centered PCM mix.
            // This is not the nonlinear analog resistor-network model.
            sum+=int(v)*(bit?1:-1);
        }
    }
    return sum;
}
}
