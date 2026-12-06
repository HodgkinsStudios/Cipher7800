#include "MemoryBus.hpp"
#include <stdexcept>
namespace cipher7800 {
namespace {
uint16_t ramIndex(uint16_t a){
    if(a>=0x40&&a<=0xff)return uint16_t(0x800+a);
    if(a>=0x240&&a<=0x27f)return uint16_t(0x800+(a&0xff));
    if(a>=0x340&&a<=0x37f)return uint16_t(0x900+(a&0xff));
    if(a>=0x140&&a<=0x1ff)return uint16_t(0x900+(a&0xff));
    if(a>=0x1800&&a<=0x27ff)return uint16_t(a-0x1800);
    if(a>=0x2800&&a<=0x3fff)return uint16_t(0x800+((a-0x2800)&0x7ff));
    return 0xffff;
}
}
bool MemoryBus::slowAccess(uint16_t a) const {
    if(!mariaEnabled())return true; // 2600-speed CPU path (partial 2600 support).
    return !cartridge_.pokeyAt(a) &&
        ((a<0x0400 && (a&0xff)<0x20) ||
         (a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)||
         (a>=0x0480&&a<=0x04ff)||(a>=0x0580&&a<=0x05ff));
}
MemoryBus::Access MemoryBus::clockCpuAccess(uint16_t a,bool writing,uint8_t value){
    if(replayCursor_<journalSize_){
        const auto access=journal_[replayCursor_];
        // A mismatch would indicate nondeterminism in the instruction interpreter.
        if(access.address!=a||access.write!=writing||(writing&&access.value!=value))
            throw std::logic_error("CPU bus transcript mismatch");
        cpuClocked_+=access.clocks;slowHalfCycles_+=access.slow;
        return access;
    }
    // The slow/fast qualification belongs to the started bus access,
    // not to any debugger or external decode change while suspended.
    if(!partialClock_){
        const bool slow=slowAccess(a);
        pendingAccess_={a,value,writing,slow,1u+unsigned(slow&&((slowHalfCycles_+slowRemainder_)&1u))};
    }
    const auto access=pendingAccess_;
    if(access.address!=a||access.write!=writing||(writing&&access.value!=value))
        throw std::logic_error("CPU partial bus access mismatch");
    if(cpuClock_){
        partialClock_+=cpuClock_(access.clocks-partialClock_);
        if(partialClock_<access.clocks)throw WindowEnd{};
    }
    partialClock_=0;cpuClocked_+=access.clocks;slowHalfCycles_+=access.slow;
    return access;
}
void MemoryBus::recordAccess(Access access){
    if(journalSize_>=journal_.size())throw std::logic_error("CPU bus transcript overflow");
    access.irqSources=irqSources();access.nmi=nmiEdge_;
    journal_[journalSize_++]=access;++replayCursor_;
}
uint8_t MemoryBus::cpuRead(uint16_t a){
    const bool replay=replayCursor_<journalSize_;
    auto access=clockCpuAccess(a,false,0);
    if(replay){++replayCursor_;return access.value;}
    access.value=cpuReadPins(a);dataBus_=access.value;recordAccess(access);return access.value;
}
uint8_t MemoryBus::cpuFetchOpcode(uint16_t a){
    const bool realFetch=replayCursor_>=journalSize_;
    const uint8_t opcode=cpuRead(a);
    // PAL firmware can transfer to the external cartridge with INPTCTRL $06
    // before the game locks it. Lock is not required for native CPU fetches.
    if(realFetch&&!nativeOpcodeSeen_&&cartridge_.loaded()&&(control_&14u)==6u&&!biosOverlay_&&
       (a>=0x4000u||(a>=0x3000u&&cartridge_.banksetExtended()&&!hscMapped(a)))&&!expansion_.ramMapped(a)&&(!cartridge_.pokeyAt(a)||(a>=0x4000u&&cartridge_.pokeyWriteOnly4000()))){
        nativeOpcodeSeen_=true;nativeEntryPc_=a;
    }
    return opcode;
}
void MemoryBus::cpuWrite(uint16_t a,uint8_t value){
    const bool replay=replayCursor_<journalSize_;
    const auto access=clockCpuAccess(a,true,value);
    if(replay){++replayCursor_;return;}
    dataBus_=value;write(a,value);recordAccess(access);
}
uint8_t MemoryBus::cpuReadPins(uint16_t a) const {
    // In native mode the TIA input register is selected by A3:A0;
    // A4 is a write-side address bit. Input pins drive D7 only, while
    // low bits retain the last bus value. Collision/TIA video remains
    // unimplemented and is not exposed as write-register readback.
    const bool native=mariaEnabled();
    const bool tiaSelected=native ? (a<0x0400u && (a&0xffu)<0x20u)
                                  : ((a&0x1080u)==0);
    // The read-side TIA decoder uses A3:A0 in both modes. In 2600 mode
    // the wider write decoder must not leak register storage to the CPU.
    if(tiaSelected){
        const unsigned r=a&15u;
        if(r>=8u&&r<=13u){
            const uint16_t canonical=native?uint16_t((a&0xff00u)|r):uint16_t(r);
            return uint8_t((dataBus_&0x7fu)|(read(canonical)&0x80u));
        }
        if(r<8u)return uint8_t(dataBus_&(r==6u?0x7fu:0x3fu)); // collision pins not modeled
        return dataBus_;
    }
    // MARIA registers are write-only except MSTAT. Its VBLANK pin
    // drives D7; unused bits are not register storage.
    if(mariaEnabled()&&a<0x0400u&&(a&0xffu)>=0x20u&&(a&0xffu)<0x40u){
        if((a&0x3fu)==0x28u)return uint8_t((dataBus_&0x7fu)|(maria_.vblank?0x80u:0u));
        return dataBus_;
    }
    // An empty external socket has no data driver. Preserve the last
    // driven bus byte during the PAL BIOS cartridge-presence probe. Do
    // not apply this to unmapped gaps of an inserted cartridge.
    if(native&&a>=0x4000u&&!cartridge_.loaded()&&!expansion_.ramMapped(a)&&
       (!biosOverlay_||bios_.bytes().empty()||size_t(a)<0x10000u-bios_.bytes().size()))return dataBus_;
    return read(a);
}
uint8_t MemoryBus::read(uint16_t a) const{
    // BIOS overlay is independent of the MARIA/RAM enable line.
    const auto& biosBytes=bios_.bytes();
    if(biosOverlay_&&!biosBytes.empty()&&size_t(a)>=0x10000u-biosBytes.size())
        return biosBytes[size_t(a)-(0x10000u-biosBytes.size())];
    if(!mariaEnabled()){
        // A12 selects cartridge, A7 selects TIA/RIOT, A9 selects RIOT
        // register vs RAM. This models the internal 2600-mode address decode
        // for BIOS execution, NOT 2600 cartridge banking or TIA graphics.
        if(!(a&0x1000u)){
            if(!(a&0x80u)){
                const unsigned r=a&15u;
                if(r>=8u&&r<=11u)return tia_.paddlePin(r-8u);
                if(r==12u||r==13u)return tia_.read(r);
                return 0; // debugger view: no modeled collisions or driven input bits
            }
            if(a&0x200u)return riot_.read(a);
            return riot_.ram[a&0x7fu];
        }
        return a>=0x4000?cartridge_.read(a):0xff;
    }
    // Pass-through HSC ROM/RAM responds before cartridge/console shadows.
    if(hscMapped(a))return highScore_.read(a);
    if(expansion_.ramMapped(a))return expansion_.readRam(a,false);
    if(expansion_.ymMapped(a))return expansion_.ym().read(a&1u);
    if(expansion_.pokeyMapped(a))return expansion_.pokey().read(a&15u);
    if(expansion_.secondPokeyWindow(a)){
        if(const auto* p=cartridge_.pokeyAt(uint16_t(a-0x10)))return p->read(a&15u);
        return 0xff;
    }
    if(expansion_.ioClaimed(a))return 0xff;
    if(ymMapped(a))return ym_.read(a&1u);
    if(covoxMapped(a))return 0xff; // write-only DAC
    if(a>=0x3000&&a<0x4000&&cartridge_.banksetExtended())return cartridge_.read(a);
    if(const Pokey* pokey=cartridge_.pokeyAt(a))
        if(!(a>=0x4000 && cartridge_.pokeyWriteOnly4000()))return pokey->read(uint8_t(a&15u));
    const uint16_t ri=ramIndex(a);if(ri!=0xffff)return ram_[ri];
    if(a<0x0400 && (a&0xff)<0x40){
        const uint8_t r=a&0x3f;
        if(r<0x20){
            // Two-button fire inputs INPT0-3 are enabled only when SWCHB's
            // port-B bits 2/4 are OUTPUTs driven LOW. Software toggles this
            // through RIOT at runtime; evaluate at the actual read, not at
            // the last frontend input update. Attached paddles provide
            // their analog pin state; disconnected analog inputs stay low.
            if(r>=8u && r<=11u){
                if(tia_.paddleConnected[(r-8u)/2])return tia_.paddlePin(r-8u);
                const unsigned selector=r<10u?2u:4u;
                const uint8_t bit=uint8_t(1u<<selector);
                const bool twoButton=(control_&8u)==0 && (riot_.portBDirection&bit)!=0 &&
                                      (riot_.portBOutput&bit)==0;
                return twoButton ? tia_.read(r) : uint8_t(0);
            }
            return tia_.read(r);
        }
        return r==0x28 ? uint8_t(maria_.vblank?0x80:0x00) : maria_.registers[r-0x20];
    }
    if((a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)){return riot_.read(a);}
    if((a>=0x0480&&a<=0x04ff)||(a>=0x0580&&a<=0x05ff))return riot_.ram[a&0x7f];
    if(a>=0x4000){
        return cartridge_.read(a);
    }
    return 0xff;
}
uint8_t MemoryBus::dmaRead(uint16_t a) const {
    // Bankset selects the MARIA half only during DMA. CPU reads (including
    // reset vectors and debugger reads) always use the SALLY half.
    if(mariaEnabled()&&hscMapped(a))return dataBus_=highScore_.read(a);
    if(mariaEnabled()&&expansion_.ramMapped(a))return dataBus_=expansion_.readRam(a,true);
    if(mariaEnabled()&&expansion_.ioClaimed(a))return dataBus_=0xff;
    if(ymMapped(a))return dataBus_=0xff; // CPU-only expansion register decode
    if(mariaEnabled()&&cartridge_.souper()&&cartridge_.supportedMapper()&&a>=0x4000 &&
        (!biosOverlay_||bios_.bytes().empty()||size_t(a)<0x10000u-bios_.bytes().size()))
        return dataBus_=cartridge_.read(a,true);
    if(cartridge_.bankset()&&(a>=0x4000||(a>=0x3000&&cartridge_.banksetExtended())))return dataBus_=cartridge_.read(a,true);
    if(mariaEnabled()&&((a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)))
        return dataBus_=riot_.peek(a);
    // Keep the remaining DMA read decode unchanged until its I/O chip-select and
    // open-bus behavior can be independently verified. Its returned
    // data still drives the shared bus latch.
    return dataBus_=read(a);
}
void MemoryBus::write(uint16_t a,uint8_t v){
    // Before lock, every write in the TIA/INPTCTRL decode updates the
    // external control latch, even when the same write also reaches TIA.
    const bool controlAddress=mariaEnabled()?(a<0x400u&&(a&0xffu)<0x20u):
        ((a&0x1080u)==0&&(a&0x20u)==0);
    const bool wasMaria=mariaEnabled();
    if(controlAddress){
        if(controlWrites_<2u)++controlWrites_;
        if(!controlLocked_){control_=v&15u;biosOverlay_=(v&4u)==0;controlLocked_=(v&1u)!=0;}
        // Decode the write with the *old* mode; new state takes effect on
        // the following bus access. A simultaneous TIA write is observable.
        tia_.write(a&31u,v);return;
    }
    if(!wasMaria){
        if(!(a&0x1000u)){
            if(!(a&0x80u))tia_.write(a&63u,v);
            else if(a&0x200u)riot_.write(a,v);
            else riot_.ram[a&0x7fu]=v;
        }else if(a>=0x4000)cartridge_.write(a,v);
        return;
    }
    if(hscMapped(a)){highScore_.write(a,v);return;}
    if(expansion_.ramMapped(a)){expansion_.writeRam(a,v);return;}
    if(expansion_.controlMapped(a)){expansion_.writeControl(a,v);return;}
    if(expansion_.ymMapped(a)){expansion_.ym().write(a&1u,v);return;}
    if(expansion_.pokeyMapped(a)){expansion_.pokey().write(a&15u,v);return;}
    if(expansion_.secondPokeyWindow(a)){
        if(auto* p=cartridge_.pokeyAt(uint16_t(a-0x10)))p->write(a&15u,v);
        return;
    }
    if(expansion_.ioClaimed(a))return;
    if(ymMapped(a)){ym_.write(a&1u,v);return;}
    if(covoxMapped(a)){covox_=v;return;}
    if(a>=0x3000&&a<0x4000&&cartridge_.banksetExtended())return;
    if(Pokey* pokey=cartridge_.pokeyAt(a)){pokey->write(uint8_t(a&15u),v);return;}
    const uint16_t ri=ramIndex(a);if(ri!=0xffff){ram_[ri]=v;return;}
    if(a<0x0400&&(a&0xff)<0x40){
        const uint8_t r=a&0x3f;
        if(r<0x20){
            tia_.write(r,v);
        }else {
            if(r==0x24) maria_.wsync=true;
            maria_.registers[r-0x20]=v;
        }
        return;
    }
    if((a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)){riot_.write(a,v);return;}
    if((a>=0x0480&&a<=0x04ff)||(a>=0x0580&&a<=0x05ff)){riot_.ram[a&0x7f]=v;return;}
    if(a>=0x4000)cartridge_.write(a,v);
}
}
