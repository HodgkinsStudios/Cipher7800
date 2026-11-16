#include "Hardware.hpp"
#include "Pokey.hpp"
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
    dllCursor=0;dllLatched=false; // DPP is read at start of screen, after VBLANK writes.
    currentList=0;zoneRemaining=-1;zoneFlags=0;dliPending=false;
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
void Maria::display(unsigned raster){
    const unsigned first=firstDisplayRaster();
    if(raster<first||raster>=first+unsigned(Height))return;
    auto* dest=framebuffer.data()+size_t(raster-first)*Width;
    const bool grayscale=(registers[0x1c]&0x80)!=0;
    const uint32_t background=color(registers[0],grayscale);
    const unsigned readMode=registers[0x1c]&3u;
    const Scanline& line=lineRam[showBank];
    unsigned occupied=0;
    auto pixel=[&](unsigned position,unsigned registerIndex){
        const bool colored=(registerIndex&3u)!=0;
        dest[position]=colored?color(registers[registerIndex],grayscale):background;
        occupied+=colored;
    };
    for(unsigned pos=0;pos<LineWords;++pos){
        const uint8_t word=line[pos];
        const unsigned out=pos*2u;
        if(word==0xffu){dest[out]=dest[out+1]=background;continue;}
        const unsigned palette=(word>>2)&7u;
        if(readMode==0u||readMode==1u){ // 160A / 160B; 01 is reserved.
            const unsigned reg=uint8_t((palette<<2)|(word&3u));
            pixel(out,reg);pixel(out+1u,reg);
        }else if(readMode==3u){ // 320A / 320C
            pixel(out,(palette<<2)|((word&2u)?2u:0u));
            pixel(out+1u,(palette<<2)|((word&1u)?2u:0u));
        }else{ // 320B / 320D: palette 0 or 4, two swizzled color pairs.
            const unsigned base=word&0x10u;
            pixel(out,base|((word&0x08u)?2u:0u)|((word&0x02u)?1u:0u));
            pixel(out+1u,base|((word&0x04u)?2u:0u)|(word&0x01u));
        }
    }
    scanlineTrace[raster-first].occupiedPixels=uint16_t(occupied);
}
unsigned Maria::dmaPrepare(const MemoryBus& bus,unsigned raster){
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
    unsigned cost=16u+(raster==16u?8u:0u);
    if(zoneRemaining<0){
        pending.beganNewZone=true;
        pending.dllEntryAddress=dllCursor;
        zoneFlags=bus.read(dllCursor++);
        const uint8_t hi=bus.read(dllCursor++),lo=bus.read(dllCursor++);
        currentList=uint16_t((unsigned(hi)<<8)|lo);
        zoneRemaining=int(zoneFlags&15);
        ++zoneLoads;
        // DLI timing at DLL entry is retained pending a non-regressing
        // CPU/MARIA end-of-zone model; do not move this without PAL tests.
        if((zoneFlags&0x80)!=0){dliPending=true;++dliSignals;}
    }
    if(zoneRemaining==0)cost=24u+(raster==16u?8u:0u);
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
    for(unsigned entry=0;entry<96 && cost<440;entry++){
        pending.stopReason=3;
        const uint8_t low=bus.read(ptr++);
        const uint8_t flags=bus.read(ptr++);
        if(flags==0){pending.stopReason=1;break;}
        const bool extended=(flags&0x5f)==0x40;
        const uint8_t high=bus.read(ptr++);
        const uint8_t widthFlags=extended?bus.read(ptr++):flags;
        const uint8_t pos=bus.read(ptr++);
        const bool indirect=extended&&(flags&0x20)!=0;
        if(extended)writeMode=(flags&0x80)!=0;
        const unsigned width=32u-(widthFlags&31u);
        const unsigned palette=(widthFlags>>5)&7u;
        ++pending.headers;
        if(indirect)pending.mapBase=uint16_t((uint16_t(high)<<8)+low);
        unsigned x=pos;
        const unsigned headerCost=extended?10u:8u;
        if(cost+headerCost>440u){cost=440;break;}
        cost+=headerCost;
        if(cost>=440)break;
        const uint16_t base=uint16_t((unsigned(high)+zoneOffset)<<8);
        const unsigned charsWide=(indirect&&(registers[0x1c]&0x10))?2u:1u;
        bool chargedHole=false;
        for(unsigned i=0;i<width && cost<440;i++){
            // Direct graphics and indirect character-map reads both support
            // low-byte page crossing (the previous implementation wrapped).
            // In indirect mode the DL header points at a fixed character map.
            // OFFSET selects the *raster of character graphic data*, never
            // a different page of the character map. Applying the offset
            // to both made every successive row read unrelated indices.
            const uint16_t mapPtr=uint16_t((uint16_t(high)<<8)+uint8_t(low)+i);
            const uint16_t graphicPtr=indirect?mapPtr:uint16_t(base+uint8_t(low)+i);
            const uint8_t charIndex=indirect?bus.read(mapPtr):0;
            if(indirect)++pending.mapBytes;
            for(unsigned ch=0;ch<charsWide && cost<440;ch++){
                const uint16_t graphicAddress=indirect?
                    uint16_t((uint16_t(unsigned(registers[0x14])+zoneOffset)<<8)+uint8_t(charIndex+ch)):
                    graphicPtr;
                const bool hole=(graphicAddress>=0x8000u)&&
                    (((zoneFlags&0x40)!=0&&(graphicAddress&0x1000)!=0)||
                     ((zoneFlags&0x20)!=0&&(graphicAddress&0x0800)!=0));
                if(hole){
                    ++pending.holeGraphicsBytes;
                    // Hole expansion takes a single fixed read penalty per object.
                    if(!chargedHole){
                        const unsigned holeCost=indirect?(charsWide==2?9u:6u):3u;
                        if(cost+holeCost>440u){cost=440;break;}
                        cost+=holeCost;chargedHole=true;
                    }
                    // Holey DMA is all zero data; it still occupies screen space.
                    x+=emit(x,0,palette);
                    continue;
                }
                const unsigned fetchCost=indirect?(charsWide==2?(ch==0?5u:4u):6u):3u;
                if(cost+fetchCost>440u){cost=440;break;}
                // Include sprites that return into view after the H counter
                // wraps; off-screen fetches still consume MARIA DMA time.
                if((x&255u)>=LineWords){++clippedGraphicsBytes;}
                const uint8_t data=bus.read(graphicAddress);
                if(data)++pending.nonzeroGraphicsBytes;else ++pending.zeroGraphicsBytes;
                if(indirect)++pending.characterBytes;else ++pending.directBytes;
                // Cost of a double-wide indirect character is nine MARIA
                // clocks for its two graphics bytes, not five per byte.
                cost+=fetchCost;
                x+=emit(x,data,palette);
            }
        }
    }
    if(cost>=440)pending.stopReason=2;
    pending.displayListEnd=ptr;
    --zoneRemaining;
    pending.dmaClocks=cost;
    if(raster>=first && raster-first<unsigned(Height))scanlineTrace[raster-first]=pending;
    dmaMariaCycles+=cost;
    return std::min(113u,(cost+3u)/4u);
}
unsigned Maria::renderScanline(const MemoryBus& bus,unsigned raster){
    if(raster==15u){ // priming DMA just before the first visible line
        return dmaPrepare(bus,16u);
    }
    if(raster<16u||raster>lastActiveRaster())return 0;
    showBank^=1;
    display(raster);
    // During this scanline, MARIA fills the other bank for the next line.
    if(raster<lastActiveRaster())return dmaPrepare(bus,raster+1u);
    return 0;
}
void Tia::reset(){registers.fill(0);inputPins.fill(0);wsync=false;}
uint8_t Tia::read(uint16_t a)const{
    const unsigned reg=a&31u;
    return reg>=8u && reg<=13u ? inputPins[reg-8u] : registers[reg];
}
void Tia::write(uint16_t a,uint8_t v){registers[a&31]=v;if((a&31)==2)wsync=true;}
void Riot6532::reset(){
    registers.fill(0);ram.fill(0);timerTicks=0;timerValue=0;timerDivisor=timerPrescale=1;
    timerAccumulator=0;timerUnderflow=false;timerIrqEnabled=false;
    pa7IrqEnabled=false;pa7PositiveEdge=false;pa7Flag=false;pa7Level=true;
    portAInputs=portBInputs=portAOutput=portBOutput=0xff;
    portADirection=portBDirection=0;
}
void Riot6532::observePa7(){
    // The edge latch is driven by the effective PA7 pin level, including
    // output DDR transitions. Edge detection is active even when IRQ is masked.
    const uint8_t effective=uint8_t((portAOutput&portADirection)|(portAInputs&uint8_t(~portADirection)));
    const bool next=(effective&0x80u)!=0;
    if(next!=pa7Level && next==pa7PositiveEdge)pa7Flag=true;
    pa7Level=next;
}
uint8_t Riot6532::read(uint16_t a) {
    const uint8_t reg=a&0x1f;
    if(reg==0)return uint8_t((portAOutput&portADirection)|(portAInputs&~portADirection));
    if(reg==1)return portADirection;
    if(reg==2)return uint8_t((portBOutput&portBDirection)|(portBInputs&~portBDirection));
    if(reg==3)return portBDirection;
    // A4 and A1 are don't-care for timer reads; A3 selects timer IRQ
    // enable on an INTIM read. Reading the flags clears only the PA7 latch.
    if((reg&0x05u)==0x04u){
        const uint8_t value=timerValue;
        // After underflow the 6532 counts at /1 until INTIM is read.
        // Reading INTIM acknowledges the flag and restores the divider
        // programmed by TIM1T/TIM8T/TIM64T/T1024T. Keep the edge IRQ separate.
        if(timerUnderflow){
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
    switch(reg){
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
        timerValue=v;timerDivisor=timerPrescale=uint16_t(divs[reg&3]);timerAccumulator=0;
        timerUnderflow=false;timerIrqEnabled=(a&8)!=0;
    }
}
void Riot6532::tick(unsigned cpuCycles){
    timerTicks+=cpuCycles;
    timerAccumulator+=cpuCycles;
    while(timerAccumulator>=timerDivisor){
        timerAccumulator-=timerDivisor;
        if(timerValue==0){timerUnderflow=true;timerDivisor=1;}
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
    uint8_t switches=0xff;
    if(in.pressed[12])switches&=uint8_t(~0x02);
    if(in.pressed[13])switches&=uint8_t(~0x01);
    if(in.pressed[14])switches&=uint8_t(~0x08);
    portBInputs=switches;
}
void AudioPipeline::reset(){
    clockFraction=0;tiaDivider=0;frequencyCounter={{1,1}};waveState={{0,0}};
    poly9={{0x1ff,0x1ff}};poly5={{0x1f,0x1f}};poly4={{0x0f,0x0f}};
    dividerPhase={{0,0}};readPos=writePos=count=0;
}
void AudioPipeline::advance(unsigned cpuClocks,const Tia& tia,Pokey* pokey,Pokey* extraPokey){
    // 1.79 MHz / 57 is the conventional TIA ~31.4 kHz base audio clock.
    // This is a deterministic mode-family model, not a transistor-level TIA.
    // Crucially, AUDC 8 and 9 use distinct 9/5-bit polynomials, and
    // AUDC 12/13 have an extra /3 before the pure-tone flip-flop.
    for(unsigned cycle=0;cycle<cpuClocks;++cycle){
        if(pokey)pokey->tick(1);
        if(extraPokey)extraPokey->tick(1);
        if(++tiaDivider==57){
            tiaDivider=0;
            for(unsigned ch=0;ch<2;ch++){
                const uint8_t freq=tia.registers[0x17+ch]&31;
                const uint8_t control=tia.registers[0x15+ch]&15;
                if(--frequencyCounter[ch]!=0)continue;
                frequencyCounter[ch]=uint16_t(freq+1);
                // Polynomials and divider gates belong to the channel;
                // the shift period and gating for compound modes remain
                // an approximation until compared with measured TIA output.
                const uint8_t fb4=uint8_t((poly4[ch]^(poly4[ch]>>1))&1);
                poly4[ch]=uint8_t((poly4[ch]>>1)|(fb4<<3));
                const uint8_t fb5=uint8_t((poly5[ch]^(poly5[ch]>>2))&1);
                poly5[ch]=uint8_t((poly5[ch]>>1)|(fb5<<4));
                const uint16_t fb9=uint16_t((poly9[ch]^(poly9[ch]>>4))&1);
                poly9[ch]=uint16_t((poly9[ch]>>1)|(fb9<<8));
                unsigned& phase=dividerPhase[ch];
                ++phase;
                switch(control){
                    case 0: case 11: waveState[ch]=1;break;
                    case 1: waveState[ch]=poly4[ch]&1;break;
                    case 2: if(phase%15u==0)waveState[ch]=poly4[ch]&1;break;
                    case 3: if(poly5[ch]&1)waveState[ch]=poly4[ch]&1;break;
                    case 4: case 5: waveState[ch]^=1;break;
                    case 6: if(phase%31u==0)waveState[ch]^=1;break;
                    case 7: if(poly5[ch]&1)waveState[ch]^=1;break;
                    case 8: waveState[ch]=uint8_t(poly9[ch]&1);break;
                    case 9: waveState[ch]=poly5[ch]&1;break;
                    case 10: if(phase%31u==0)waveState[ch]=poly5[ch]&1;break;
                    case 12: case 13: if(phase%3u==0)waveState[ch]^=1;break;
                    case 14: if(phase%93u==0)waveState[ch]^=1;break;
                    case 15: if(phase%3u==0)waveState[ch]=poly5[ch]&1;break;
                }
            }
        }
        clockFraction+=sampleRate;
        if(clockFraction>=cpuClock){
            clockFraction-=cpuClock;
            int amplitude=0;
            for(unsigned ch=0;ch<2;ch++){
                const unsigned volume=tia.registers[0x19+ch]&15;
                const unsigned mode=tia.registers[0x15+ch]&15;
                amplitude+=int(volume)*int((mode==0||mode==11)?1:waveState[ch]?1:-1);
            }
            if(pokey)amplitude+=pokey->mixedAmplitude()/2;
            if(extraPokey)amplitude+=extraPokey->mixedAmplitude()/2;
            const int16_t sample=muted?0:int16_t(std::clamp(amplitude*480,-32768,32767));
            queue[writePos]=sample;writePos=(writePos+1)%QueueSize;
            if(count==QueueSize)readPos=(readPos+1)%QueueSize;
            else ++count;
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
