#include "MemoryBus.hpp"
namespace cipher7800 {
namespace {
uint16_t ramIndex(uint16_t a){
    if(a>=0x40&&a<=0xff)return uint16_t(0x800+a);
    if(a>=0x140&&a<=0x1ff)return uint16_t(0x900+(a&0xff));
    if(a>=0x1800&&a<=0x27ff)return uint16_t(a-0x1800);
    if(a>=0x2800&&a<=0x3fff)return uint16_t(0x800+((a-0x2800)&0x7ff));
    return 0xffff;
}
}
uint8_t MemoryBus::read(uint16_t a) const{
    if(const Pokey* pokey=cartridge_.pokeyAt(a))return pokey->read(uint8_t(a&15u));
    const uint16_t ri=ramIndex(a);if(ri!=0xffff)return ram_[ri];
    if(a<0x0400 && (a&0xff)<0x40){
        const uint8_t r=a&0x3f;
        if(r<0x20){
            ++slowHalfCycles_;
            // Two-button fire inputs INPT0-3 are enabled only when SWCHB's
            // port-B bits 2/4 are OUTPUTs driven LOW. Software toggles this
            // through RIOT at runtime; evaluate at the actual read, not at
            // the last frontend input update. Otherwise these are paddle
            // inputs, whose analog discharge is not modeled yet (low).
            if(r>=8u && r<=11u){
                const unsigned selector=r<10u?2u:4u;
                const uint8_t bit=uint8_t(1u<<selector);
                const bool twoButton=(riot_.portBDirection&bit)!=0 &&
                                      (riot_.portBOutput&bit)==0;
                return twoButton ? tia_.read(r) : uint8_t(0);
            }
            return tia_.read(r);
        }
        return r==0x28 ? uint8_t(maria_.vblank?0x80:0x00) : maria_.registers[r-0x20];
    }
    if((a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)){++slowHalfCycles_;return riot_.read(a);}
    if((a>=0x0480&&a<=0x04ff)||(a>=0x0580&&a<=0x05ff))return riot_.ram[a&0x7f];
    if(a>=0x4000){
        const auto& bytes=bios_.bytes();
        if(biosOverlay_&&!bytes.empty()&&size_t(a)>=0x10000u-bytes.size())return bytes[size_t(a)-(0x10000u-bytes.size())];
        return cartridge_.read(a);
    }
    return 0xff;
}
void MemoryBus::write(uint16_t a,uint8_t v){
    if(Pokey* pokey=cartridge_.pokeyAt(a)){pokey->write(uint8_t(a&15u),v);return;}
    const uint16_t ri=ramIndex(a);if(ri!=0xffff){ram_[ri]=v;return;}
    if(a<0x0400&&(a&0xff)<0x40){
        const uint8_t r=a&0x3f;
        if(r<0x20){
            ++slowHalfCycles_;
            // INPTCTRL: bit2 selects cartridge over BIOS; bit0 locks until hardware reset.
            // Mirror writes are decoded by the 7800 compatibility hardware.
            if(r==1&&!controlLocked_){control_=v;biosOverlay_=(v&4)==0;controlLocked_=(v&1)!=0;}
            tia_.write(r,v);
        }else {
            if(r==0x24) maria_.wsync=true;
            maria_.registers[r-0x20]=v;
        }
        return;
    }
    if((a>=0x0280&&a<=0x02ff)||(a>=0x0380&&a<=0x03ff)){++slowHalfCycles_;riot_.write(a,v);return;}
    if((a>=0x0480&&a<=0x04ff)||(a>=0x0580&&a<=0x05ff)){riot_.ram[a&0x7f]=v;return;}
    if(a>=0x4000)cartridge_.write(a,v);
}
}
