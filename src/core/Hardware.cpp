#include "Hardware.hpp"
#include "Pokey.hpp"
#include "Ym2151.hpp"
#include "MemoryBus.hpp"
#include <algorithm>
#include <cstdint>
namespace cipher7800 {
void Maria::reset() {
    registers.fill(0);vblank=true;wsync=false;dliPending=false;
    dmaMariaCycles=0;zoneLoads=0;dliSignals=0;clippedGraphicsBytes=0;
    writeMode=false; // Hardware reset only; 5-byte DL mode persists across frames.
    startFrame();clearFrame();
}
void Maria::clearFrame(){framebuffer.fill(0xff000000u);}
void Maria::startFrame() {
    dllCursor=0;dllLatched=false;dmaStartedThisFrame=false; // DPP is read at start of screen, after VBLANK writes.
    currentList=0;zoneRemaining=-1;zoneFlags=0;dliPending=false;
    newZone=false;zoneEntry=0;
    for(auto& line:lineRam)line.fill(0xff);
    scanlineTrace.fill(MariaScanlineRecord{});
    showBank=0;
}
// Explicitly approximate NTSC palette. Future measured NTSC/PAL profiles
// can be substituted independently of line-RAM and DMA state.
uint32_t Maria::color(uint8_t code,bool grayscale){
    static constexpr uint8_t hues[16][3]={
        {255,255,255},{198,178,112},{208,139,84},{224,112,94},
        {222,98,140},{194,94,191},{159,105,221},{120,132,236},
        {95,166,225},{85,197,204},{92,213,163},{118,219,120},
        {165,217,94},{206,206,81},{226,187,77},{223,173,112}};
    const unsigned v=code&15;
    if(v==0)return 0xff000000u;
    const unsigned intensity=(v*255u)/15u;
    if(grayscale||(code>>4)==0)return 0xff000000u|(intensity<<16)|(intensity<<8)|intensity;
    const unsigned h=(code>>4)&15;
    auto component=[&](int i){return (unsigned(hues[h][i])*intensity+127u)/255u;};
    return 0xff000000u|(component(0)<<16)|(component(1)<<8)|component(2);
}
// MARIA's physical line RAM is 160 x 5 bits per bank.  DMA writes five-bit
// words; CTRL read mode maps those words to color registers *when displayed*.
// This separation is essential when an extended header changes write mode
// partway through a line or CPU changes read mode between DMA and playback.
void Maria::beginRaster(unsigned raster){
    displayedPixels=0;
    if(raster>=16u&&raster<=lastActiveRaster())showBank^=1;
}
void Maria::displayUntil(unsigned raster,unsigned mariaClocks,bool enabled){
    const unsigned first=firstDisplayRaster();
    if(raster<first||raster>=first+unsigned(Height)||mariaClocks<=134u)return;
    const unsigned end=std::min(unsigned(Width),mariaClocks-134u);
    if(end<=displayedPixels)return;
    auto* dest=framebuffer.data()+size_t(raster-first)*Width;
    if(!enabled){std::fill(dest+displayedPixels,dest+end,0xff000000u);displayedPixels=end;return;}
    const bool grayscale=(registers[0x1c]&0x80)!=0;
    const uint32_t background=color(registers[0],grayscale);
    const unsigned readMode=registers[0x1c]&3u;
    const Scanline& line=lineRam[showBank];
    unsigned occupied=0;
    for(unsigned out=displayedPixels;out<end;++out){
        const uint8_t word=line[out/2u];
        if(word==0xffu){dest[out]=background;continue;}
        const unsigned palette=(word>>2)&7u;
        unsigned reg=0;
        if(readMode<=1u)reg=(palette<<2)|(word&3u);
        else if(readMode==3u)reg=(palette<<2)|((word&(out&1u?1u:2u))?2u:0u);
        else { // Read mode 10: B4 selects palette, B1/B0 are color MSB,
            // B3/B2 are color LSB. The old renderer inverted the two bits.
            reg=(word&0x10u)|((word&(out&1u?1u:2u))?2u:0u)|((word&(out&1u?4u:8u))?1u:0u);
        }
        const bool colored=(reg&3u)!=0;
        dest[out]=colored?color(registers[reg],grayscale):background;
        occupied+=colored;
    }
    scanlineTrace[raster-first].occupiedPixels+=uint16_t(occupied);
    displayedPixels=end;
}
void Maria::loadZone(const MemoryBus& bus){
    zoneEntry=dllCursor;
    zoneFlags=bus.dmaRead(dllCursor++);
    const uint8_t hi=bus.dmaRead(dllCursor++),lo=bus.dmaRead(dllCursor++);
    currentList=uint16_t((unsigned(hi)<<8)|lo);
    zoneRemaining=int(zoneFlags&15);
    newZone=true;
    ++zoneLoads;
    if(zoneFlags&0x80u){dliPending=true;++dliSignals;}
}
unsigned Maria::dmaPrepare(const MemoryBus& bus,unsigned raster,unsigned startDelayClocks){
    // Render next raster into the inactive bank. No CPU-visible MARIA RAM.
    Scanline& line=lineRam[showBank^1u];line.fill(0xff);
    MariaScanlineRecord empty{};
    const unsigned first=firstDisplayRaster();
    if(raster>=first && raster-first<unsigned(Height)){
        scanlineTrace[raster-first]=empty;
        scanlineTrace[raster-first].ctrl=registers[0x1c];
        scanlineTrace[raster-first].dmaEnabled=dmaEnabled();
    }
    if(!dmaEnabled()||raster>lastActiveRaster())return 0;
    if(!dllLatched){
        dllCursor=uint16_t((unsigned(registers[0x0c])<<8)|registers[0x10]);
        dllLatched=true;
    }
    MariaScanlineRecord pending{};
    pending.ctrl=registers[0x1c];pending.dmaEnabled=true;
    // Cost table is in 7.16MHz MARIA clocks; four MARIA clocks equal
    // one normal-speed SALLY CPU clock. Scanline budget still approximate.
    // Measured MARIA startup overhead: one additional 8-clock charge on
    // the first DMA scanline of the frame (not on subsequent DLL zones).
    // 454 master clocks per raster, with DMA starting at clock 28.
    // The remaining 426 clocks are an upper bound, not a claim of an
    // independently measured silicon DMA-kill phase. Never render bytes
    // beyond the scheduler's available interval.
    const unsigned dmaLimit=454u-28u-std::min(startDelayClocks,4u);
    const unsigned firstDmaExtra=dmaStartedThisFrame?0u:8u;
    dmaStartedThisFrame=true;
    unsigned cost=16u+firstDmaExtra;
    if(zoneRemaining<0)loadZone(bus);
    pending.beganNewZone=newZone;
    if(newZone)pending.dllEntryAddress=zoneEntry;
    newZone=false;
    if(zoneRemaining==0)cost=24u+firstDmaExtra;
    const unsigned zoneOffset=unsigned(zoneRemaining)&15u;
    pending.displayList=currentList;pending.zoneOffset=uint8_t(zoneOffset);
    pending.zoneFlags=zoneFlags;
    const bool kangaroo=(registers[0x1c]&4u)!=0;
    // Internal H coordinate is 8-bit 160-word units; 160..255 is offscreen.
    // Write priority is last nontransparent word, independent of READ MODE.
    uint16_t ptr=currentList;
    auto put=[&](unsigned x,uint8_t word){
        const unsigned wrapped=x&255u;
        if(wrapped>=LineWords)return;
        // The two least significant bits control transparency even in
        // write mode 1 (160B/320B/320C), regardless of bits 2..4.
        if((word&3u)==0u&&!kangaroo)return;
        line[wrapped]=word;
    };
    auto emit=[&](unsigned x,uint8_t data,unsigned palette)->unsigned{
        if(!writeMode){
            for(unsigned i=0;i<4;i++){
                const uint8_t word=uint8_t(((palette&7u)<<2)|((data>>(6u-2u*i))&3u));
                put(x+i,word);
            }
            return 4; // Four 160-pixel words/byte, regardless of read mode.
        }
        for(unsigned i=0;i<2;i++){
            const unsigned shift=i==0?6u:4u;
            const unsigned shiftMiddle=i==0?2u:0u;
            const uint8_t word=uint8_t(((palette&4u)<<2)|(((data>>shiftMiddle)&3u)<<2)|((data>>shift)&3u));
            put(x+i,word);
        }
        return 2; // Two 160-pixel words/byte, regardless of read mode.
    };
    for(unsigned entry=0;entry<96 && cost<dmaLimit;entry++){
        pending.stopReason=3;
        // Header bytes are individual two-master-clock bus transactions.
        // Preserve every fully completed read (including the shared bus
        // latch) when the aggregate DMA deadline cuts a header short. Do
        // not commit a partially fetched object's mode or graphics state.
        // Startup/shutdown already includes the null-header overhead.
        unsigned headerBytes=0;
        auto fetchHeader=[&](uint8_t& value){
            if(cost+2u*(headerBytes+1u)>dmaLimit){cost=dmaLimit;return false;}
            value=bus.dmaRead(ptr++);++headerBytes;return true;
        };
        uint8_t low=0,flags=0,high=0,widthFlags=0,pos=0;
        if(!fetchHeader(low)||!fetchHeader(flags))break;
        // NULL headers ignore bits 7 and 5; bit 6 distinguishes extended headers.
        if((flags&0x5fu)==0){pending.stopReason=1;break;}
        const bool extended=(flags&0x5f)==0x40;
        const unsigned headerCost=extended?10u:8u;
        if(!fetchHeader(high))break;
        widthFlags=flags;
        if(extended&&!fetchHeader(widthFlags))break;
        if(!fetchHeader(pos))break;
        const bool indirect=extended&&(flags&0x20)!=0;
        if(extended)writeMode=(flags&0x80)!=0;
        const unsigned width=32u-(widthFlags&31u);
        const unsigned palette=(widthFlags>>5)&7u;
        ++pending.headers;
        if(indirect)pending.mapBase=uint16_t((uint16_t(high)<<8)+low);
        unsigned x=pos;
        cost+=headerCost;
        if(cost>=dmaLimit)break;
        const uint16_t base=uint16_t((unsigned(high)+zoneOffset)<<8);
        const unsigned charsWide=(indirect&&(registers[0x1c]&0x10))?2u:1u;
        bool chargedHole=false;
        for(unsigned i=0;i<width && cost<dmaLimit;i++){
            // Direct graphics and indirect character-map reads both support
            // low-byte page crossing (the previous implementation wrapped).
            // In indirect mode the DL header points at a fixed character map.
            // OFFSET selects the *raster of character graphic data*, never
            // a different page of the character map. Applying the offset
            // to both made every successive row read unrelated indices.
            const uint16_t mapPtr=uint16_t((uint16_t(high)<<8)+uint8_t(low)+i);
            const uint16_t graphicPtr=indirect?mapPtr:uint16_t(base+uint8_t(low)+i);
            if(indirect&&cost+3u>dmaLimit){cost=dmaLimit;break;}
            const uint8_t charIndex=indirect?bus.dmaRead(mapPtr):0;
            if(indirect)++pending.mapBytes;
            for(unsigned ch=0;ch<charsWide && cost<dmaLimit;ch++){
                const uint16_t graphicAddress=indirect?
                    // The second byte is the next full bus address, not a
                    // wrapped character index within the same page.
                    uint16_t((unsigned(registers[0x14])+zoneOffset)*256u+unsigned(charIndex)+ch):
                    graphicPtr;
                const bool hole=(graphicAddress>=0x8000u)&&
                    (((zoneFlags&0x40)!=0&&(graphicAddress&0x1000)!=0)||
                     ((zoneFlags&0x20)!=0&&(graphicAddress&0x0800)!=0));
                if(hole){
                    ++pending.holeGraphicsBytes;
                    // Hole expansion takes a single fixed read penalty per object.
                    if(!chargedHole){
                        const unsigned holeCost=indirect?(charsWide==2?9u:6u):3u;
                        if(cost+holeCost>dmaLimit){cost=dmaLimit;break;}
                        cost+=holeCost;chargedHole=true;
                    }
                    // Holey DMA is all zero data; it still occupies screen space.
                    x+=emit(x,0,palette);
                    continue;
                }
                // Model the map access (3 clocks) followed by each graphics
                // access (3 clocks). Charge the map with the first byte in
                // this aggregate scheduler; a five-clock remainder cannot
                // finish the first double-wide fetch. Preserve the separate
                // fixed hole penalty above; mixed-hole phases remain unmeasured.
                const unsigned fetchCost=indirect?(ch==0?6u:3u):3u;
                if(cost+fetchCost>dmaLimit){cost=dmaLimit;break;}
                // Include sprites that return into view after the H counter
                // wraps; off-screen fetches still consume MARIA DMA time.
                if((x&255u)>=LineWords){++clippedGraphicsBytes;}
                const uint8_t data=bus.dmaRead(graphicAddress);
                if(data)++pending.nonzeroGraphicsBytes;else ++pending.zeroGraphicsBytes;
                if(indirect)++pending.characterBytes;else ++pending.directBytes;
                // Cost of a double-wide indirect character is nine MARIA
                // clocks including its map access.
                cost+=fetchCost;
                x+=emit(x,data,palette);
            }
        }
    }
    if(cost>=dmaLimit)pending.stopReason=2;
    pending.displayListEnd=ptr;
    --zoneRemaining;
    // DLL fetch is part of the preceding zone's shutdown (the extra
    // eight clocks already budgeted above). Its DLI bit signals after
    // that DMA, not during the first graphics fetch of the new zone.
    // The latched entry cannot be modified by CPU writes between DMAs.
    // Long shutdown still fetches the following DLL entry when the last
    // active raster ends a zone. Its DLI may signal even though that next
    // zone has no visible rows; omitting it strands frame-counter waits.
    if(zoneRemaining<0)loadZone(bus);
    pending.dmaClocks=cost;
    if(raster>=first && raster-first<unsigned(Height))scanlineTrace[raster-first]=pending;
    dmaMariaCycles+=cost;
    return (cost+3u)/4u;
}
unsigned Maria::prepareRaster(const MemoryBus& bus,unsigned raster,unsigned startDelayClocks){
    if(raster==15u){ // end-of-blank DLL latch; first object DMA is on raster 16.
        if(!dmaEnabled())return 0;
        dllCursor=uint16_t((unsigned(registers[0x0c])<<8)|registers[0x10]);
        dllLatched=true;loadZone(bus);
        // Hardware measurements establish an additional eight clocks per
        // frame, not the exact placement. Model them on the DLL latch.
        dmaStartedThisFrame=true;dmaMariaCycles+=8u;return 2u;
    }
    if(raster<16u||raster>lastActiveRaster())return 0;
    // During this scanline, MARIA fills the other bank for the next line.
    if(raster<lastActiveRaster())return dmaPrepare(bus,raster+1u,startDelayClocks);
    return 0;
}
void Tia::reset(){registers.fill(0);inputPins.fill(0);triggerLatchedLow.fill(false);paddleCharge.fill(0);wsync=false;}
void Tia::setPaddles(unsigned port,bool connected,uint16_t first,uint16_t second){
    if(port>=2)return;
    if(paddleConnected[port]!=connected){paddleCharge[port*2]=paddleCharge[port*2+1]=0;}
    paddleConnected[port]=connected;
    paddlePosition[port*2]=first;paddlePosition[port*2+1]=second;
}
void Tia::tickPaddles(unsigned clocks){
    if((registers[1]&0x80u)||(!paddleConnected[0]&&!paddleConnected[1]))return;
    for(unsigned i=0;i<4;++i)if(paddleConnected[i/2]&&paddleCharge[i]<PaddleFull){
        const uint64_t period=paddleClocks(paddlePosition[i]);
        const uint64_t increment=(PaddleFull+period-1)/period;
        paddleCharge[i]=std::min(PaddleFull,paddleCharge[i]+increment*clocks);
    }
}
void Tia::setTriggerPin(unsigned player,uint8_t value){
    inputPins[4u+player]=value;
    if((registers[1]&0x40u)&&!(value&0x80u))triggerLatchedLow[player]=true;
}
uint8_t Tia::read(uint16_t a)const{
    const unsigned reg=a&31u;
    if(reg>=8u && reg<=11u && paddleConnected[(reg-8u)/2])return paddlePin(reg-8u);
    if(reg>=12u && reg<=13u && (registers[1]&0x40u))
        return triggerLatchedLow[reg-12u]?0u:0x80u;
    return reg>=8u && reg<=13u ? inputPins[reg-8u] : registers[reg];
}
void Tia::write(uint16_t a,uint8_t v){
    const unsigned reg=a&63u;
    if(reg>0x2cu)return; // unused write decode, not mirrors of $00-$1f
    if(reg==0x2bu){for(unsigned i=0x20;i<=0x24;++i)registers[i]=0;} // HMCLR
    if(reg==1u){
        if(v&0x80u)paddleCharge.fill(0);
        // VBLANK D6 enables the two independent active-low trigger latches.
        // Rewriting D6=1 preserves a latched press; D6=0 clears both.
        if(!(v&0x40u))triggerLatchedLow.fill(false);
        else for(unsigned p=0;p<2;++p)
            if(!(inputPins[4u+p]&0x80u))triggerLatchedLow[p]=true;
    }
    registers[reg]=v;if(reg==2u)wsync=true;
}
void Riot6532::reset(){
    registers.fill(0);ram.fill(0);timerTicks=0;timerValue=0;timerDivisor=timerPrescale=1;
    timerAccumulator=0;timerUnderflow=false;timerJustUnderflowed=false;timerIrqEnabled=false;
    pa7IrqEnabled=false;pa7PositiveEdge=false;pa7Flag=false;pa7Level=true;
    // RES clears both output latches and DDRs; external input pull-ups
    // are independent of the latched output value.
    portAInputs=portBInputs=0xff;portAOutput=portBOutput=0;
    portADirection=portBDirection=0;
}
void Riot6532::observePa7(){
    // The edge latch is driven by the effective PA7 pin level, including
    // output DDR transitions. Port A senses the actual pin: an external
    // grounded switch can hold it low even with a high output latch.
    // Edge detection is active even when IRQ is masked.
    const uint8_t effective=uint8_t(portAInputs & (portAOutput | uint8_t(~portADirection)));
    const bool next=(effective&0x80u)!=0;
    if(next!=pa7Level && next==pa7PositiveEdge)pa7Flag=true;
    pa7Level=next;
}
// MARIA does not perform a CPU-qualified RIOT I/O transaction. Preserve
// the current provisional bus value without acknowledging or arming IRQs.
uint8_t Riot6532::peek(uint16_t a) const {
    const uint8_t reg=a&0x1f;
    switch(reg&7u){
        case 0:return uint8_t(portAInputs & (portAOutput | uint8_t(~portADirection)));
        case 1:return portADirection;
        case 2:return uint8_t((portBOutput&portBDirection)|(portBInputs&~portBDirection));
        case 3:return portBDirection;
        default:break;
    }
    return (reg&1u)?uint8_t((timerUnderflow?0x80:0)|(pa7Flag?0x40:0)):timerValue;
}
uint8_t Riot6532::read(uint16_t a) {
    const uint8_t reg=a&0x1f;
    if((reg&7u)==0)return uint8_t(portAInputs & (portAOutput | uint8_t(~portADirection)));
    if((reg&7u)==1)return portADirection;
    if((reg&7u)==2)return uint8_t((portBOutput&portBDirection)|(portBInputs&~portBDirection));
    if((reg&7u)==3)return portBDirection;
    // A4 and A1 are don't-care for timer reads; A3 selects timer IRQ
    // enable on an INTIM read. Reading the flags clears only the PA7 latch.
    if((reg&0x05u)==0x04u){
        const uint8_t value=timerValue;
        // After underflow the 6532 counts at /1 until INTIM is read.
        // Reading INTIM acknowledges the flag and restores the divider
        // programmed by TIM1T/TIM8T/TIM64T/T1024T. Keep the edge IRQ separate.
        if(timerUnderflow&&!timerJustUnderflowed){
            timerUnderflow=false;
            timerDivisor=timerPrescale;
            timerAccumulator=0;
        }
        timerIrqEnabled=(a&8u)!=0;
        return value;
    }
    if((reg&0x05u)==0x05u){
        const uint8_t flags=uint8_t((timerUnderflow?0x80:0)|(pa7Flag?0x40:0));
        pa7Flag=false;
        return flags;
    }
    return registers[a&0x7f];
}
void Riot6532::write(uint16_t a,uint8_t v){
    const uint8_t reg=a&0x1f;
    registers[a&0x7f]=v;
    // Port registers decode A2:A0; A3/A4 are ignored.
    switch(reg&7u){
        case 0:portAOutput=v;observePa7();break;
        case 1:portADirection=v;observePa7();break;
        case 2:portBOutput=v;break;
        case 3:portBDirection=v;break;
        default:break;
    }
    if((reg&0x14u)==0x04u){
        // Write $284-$287 / $28C-$28F: data ignored, address bits
        // select rising/falling edge and IRQ enable. Pending flag retained.
        pa7PositiveEdge=(a&1u)!=0;
        pa7IrqEnabled=(a&2u)!=0;
    }
    if((reg&0x14u)==0x14u){
        static constexpr unsigned divs[4]={1,8,64,1024};
        // A simultaneous wrap has priority over the timer acknowledge.
        // The new reload value and programmed divider still latch, but
        // the timer remains in its forced /1 mode until acknowledged.
        const bool coincidentWrap=timerJustUnderflowed;
        timerValue=v;timerPrescale=uint16_t(divs[reg&3]);
        timerDivisor=coincidentWrap?1u:timerPrescale;
        // The first decrement is one phi2 after the write, not one full
        // prescaler interval later. 52 at /8 expires at 52*8+1=417.
        timerAccumulator=timerDivisor-1u;
        timerUnderflow=coincidentWrap;timerIrqEnabled=(a&8)!=0;
    }
}
void Riot6532::tick(unsigned cpuCycles){
    if(!cpuCycles)return;
    timerTicks+=cpuCycles;
    timerJustUnderflowed=false;
    timerAccumulator+=cpuCycles;
    while(timerAccumulator>=timerDivisor){
        timerAccumulator-=timerDivisor;
        if(timerValue==0){
            timerUnderflow=true;timerDivisor=1;
            timerJustUnderflowed=(timerAccumulator==0);
        }
        --timerValue;
    }
}
void Riot6532::setInputs(const ConsoleInputs& in){
    uint8_t joy=0xff;
    if(in.pressed[3])joy&=uint8_t(~0x80);
    if(in.pressed[2])joy&=uint8_t(~0x40);
    if(in.pressed[1])joy&=uint8_t(~0x20);
    if(in.pressed[0])joy&=uint8_t(~0x10);
    if(in.pressed[9])joy&=uint8_t(~0x08);
    if(in.pressed[8])joy&=uint8_t(~0x04);
    if(in.pressed[7])joy&=uint8_t(~0x02);
    if(in.pressed[6])joy&=uint8_t(~0x01);
    portAInputs=joy;
    observePa7();
    uint8_t switches=uint8_t((portBInputs&0xc0u)|0x3fu);
    if(in.pressed[12])switches&=uint8_t(~0x02);
    if(in.pressed[13])switches&=uint8_t(~0x01);
    if(in.pressed[14])switches&=uint8_t(~0x08);
    portBInputs=switches;
}
void AudioPipeline::reset(){
    clockFraction=0;tiaDivider=0;tiaArea=0;pokeyArea=0;
    for(auto& channel:tiaChannels)channel.reset();
    fmResampler.reset();fmLastSample=0;covoxArea=0;readPos=writePos=count=0;
}
void AudioPipeline::advance(unsigned cpuClocks,const Tia& tia,Pokey* pokey,Pokey* extraPokey,Ym2151* ym,Pokey* expansionPokey,Ym2151* expansionYm,int covox){
    // Existing 7800 base-clock domain: 57 slots per TIA audio tick.
    // The digital counter feedback is modeled, not the physical audio phases.
    const auto* fmClock=ym?ym:expansionYm;
    for(unsigned cycle=0;cycle<cpuClocks;++cycle){
        // Integrate the actual held digital POKEY level over this interval,
        // not a point sample after advancing its timers. Preserve the old
        // nominal gain of 240 PCM units per volume step without truncating
        // each chip's odd-valued signed output before summation.
        const int pokeyLevel=240*((pokey?pokey->mixedAmplitude():0)+
            (extraPokey?extraPokey->mixedAmplitude():0)+
            (expansionPokey?expansionPokey->mixedAmplitude():0));
        // High-pass latch output can change between master-clock edges.
        // Use an exact half-clock interval without rounding either level.
        const auto midpointDelta=[](const Pokey* p){return p&&p->hasMidpointEvent()?p->mixedAmplitude(true)-p->mixedAmplitude():0;};
        const int pokeyMid=pokeyLevel+240*(midpointDelta(pokey)+midpointDelta(extraPokey)+midpointDelta(expansionPokey));
        const int64_t fullPokeyArea=int64_t(pokeyLevel+pokeyMid)*sampleRate;
        if(pokey)pokey->tick(1);
        if(extraPokey)extraPokey->tick(1);
        if(expansionPokey)expansionPokey->tick(1);
        if(expansionYm)expansionYm->tick(2);
        if(ym)ym->tick(2); // reference expansion model: two YM clocks per SALLY base slot
        if(fmClock&&fmClock->samples()!=fmLastSample){
            fmLastSample=fmClock->samples();
            fmResampler.push((ym?ym->mono():0)+(expansionYm?expansionYm->mono():0));
        }
        // A level is held over the current base-clock interval. A generator
        // edge at its end affects the next interval, not the elapsed one.
        int tiaLevel=0;
        for(unsigned ch=0;ch<2;++ch)
            tiaLevel+=int(tia.registers[0x19+ch]&15u)*(tiaChannels[ch].output()?480:-480);
        clockFraction+=sampleRate;
        if(clockFraction>=cpuClock){
            clockFraction-=cpuClock;
            tiaArea+=int64_t(tiaLevel)*(int64_t(sampleRate)-clockFraction);
            const int tiaPcm=int(tiaArea/cpuClock);
            tiaArea=int64_t(tiaLevel)*clockFraction;
            // Twice the common-denominator time allows a host boundary
            // before, on or after the midpoint of this base-clock slot.
            const int64_t elapsed=2*(int64_t(sampleRate)-int64_t(clockFraction));
            const int64_t first=std::min<int64_t>(elapsed,sampleRate);
            const int64_t part=int64_t(pokeyLevel)*first+int64_t(pokeyMid)*(elapsed-first);
            pokeyArea+=part;
            const int pokeyPcm=int(pokeyArea/(2*int64_t(cpuClock)));
            pokeyArea=fullPokeyArea-part;
            const int fm=fmClock?fmResampler.sample(unsigned(fmClock->clocks()&63u),clockFraction,sampleRate):0;
            // Integrate the held DAC level over the exact host sample interval.
            covoxArea+=int64_t(covox)*(int64_t(sampleRate)-clockFraction);
            const int dac=int(covoxArea/cpuClock);
            covoxArea=int64_t(covox)*clockFraction;
            const int16_t sample=muted?0:int16_t(std::clamp(tiaPcm+pokeyPcm+fm+dac,-32768,32767));
            queue[writePos]=sample;writePos=(writePos+1)%QueueSize;
            if(count==QueueSize)readPos=(readPos+1)%QueueSize;
            else ++count;
        }else {
            covoxArea+=int64_t(covox)*sampleRate;
            tiaArea+=int64_t(tiaLevel)*sampleRate;
            pokeyArea+=fullPokeyArea;
        }
        if(++tiaDivider==57){
            tiaDivider=0;
            for(unsigned ch=0;ch<2;++ch)
                tiaChannels[ch].tick(tia.registers[0x17+ch],tia.registers[0x15+ch]);
        }
    }
}
size_t AudioPipeline::readSamples(int16_t* dst,size_t capacity){
    if(!dst||capacity==0)return 0;
    const size_t n=std::min(capacity,count);
    for(size_t i=0;i<n;++i){dst[i]=queue[readPos];readPos=(readPos+1)%QueueSize;}
    count-=n;
    return n;
}
void VideoTiming::reset(){frames=0;scanline=0;}
}
