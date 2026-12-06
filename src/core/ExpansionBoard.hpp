#pragma once
#include "Pokey.hpp"
#include "Ym2151.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace cipher7800 {
// Two distinct expansion profiles. XM follows the documented later
// control register layout, not the early XBoard-compatible XM prototype.
// Type numbers match the explicit policy values (1 none, 2 XBoard, 3 XM).
class ExpansionBoard {
public:
    void reset(unsigned type){type_=type;ctrl_.fill(0);ram_.fill(0);pokey_.reset();ym_.reset(type_==3);}
    unsigned type()const{return type_;}
    bool attached()const{return type_>=2;}
    bool xm()const{return type_==3;}
    bool ramMapped(uint16_t a)const{
        if(type_==2)return (ctrl_[0]&8)&&a>=0x4000&&a<0x8000;
        if(!xm()||a<0x4000)return false;
        if(ctrl_[4]&1)return true; // flat 48 KiB profile
        return (a<0x6000&&(ctrl_[0]&0x20))||(a>=0x6000&&a<0x8000&&(ctrl_[0]&0x40));
    }
    uint8_t readRam(uint16_t a,bool dma)const{return ram_[ramIndex(a,dma,false)];}
    void writeRam(uint16_t a,uint8_t v){if(!xm()||!(ctrl_[4]&2))ram_[ramIndex(a,false,true)]=v;}
    bool controlMapped(uint16_t a)const{
        return type_==2?(a>=0x470&&a<0x480):xm()&&(a==0x470||a==0x471||a==0x472||a==0x478||a==0x47c);
    }
    void writeControl(uint16_t a,uint8_t v){
        if(type_==2){ctrl_[0]=v;return;}
        switch(a){
        case 0x470:
            // Late XM CNTRL5: POKEY selection can be frozen, and HSC
            // selection can become one-way (once enabled, cannot disable).
            // Keep unrelated control bits independently writable.
            if(ctrl_[4]&0x08)v=uint8_t((v&~0x10u)|(ctrl_[0]&0x10u));
            if((ctrl_[4]&0x10)&&(ctrl_[0]&0x08))v|=0x08;
            ctrl_[0]=v;break;
        case 0x478:ctrl_[1]=v;break;
        case 0x47c:ctrl_[2]=v;break;
        case 0x471:ctrl_[3]=v;break;
        case 0x472:
            // Lock latches persist until board reset; other control bits
            // remain writable. PAL HSC selection and flash/test controls
            // are not modeled by this single-firmware reference profile.
            ctrl_[4]=uint8_t(v|(ctrl_[4]&0x18u));break;
        default:break;
        }
    }
    bool pokeyMapped(uint16_t a)const{return attached()&&(ctrl_[0]&0x10)&&a>=0x450&&a<0x460;}
    bool secondPokeyWindow(uint16_t a)const{return type_==2&&(ctrl_[0]&0x10)&&a>=0x460&&a<0x470;}
    bool ymMapped(uint16_t a)const{return xm()&&(ctrl_[0]&0x80)&&a>=0x460&&a<=0x461;}
    bool hscEnabled()const{return !xm()||(ctrl_[0]&8);}
    // Later XM owns this expansion I/O range even when its devices are
    // deselected. XBoard only owns its documented expansion windows.
    bool ioClaimed(uint16_t a)const{return xm()?(a>=0x450&&a<0x480):(controlMapped(a)||pokeyMapped(a)||secondPokeyWindow(a));}
    Pokey& pokey(){return pokey_;} const Pokey& pokey()const{return pokey_;}
    Ym2151& ym(){return ym_;} const Ym2151& ym()const{return ym_;}
private:
    std::size_t ramIndex(uint16_t a,bool dma,bool writing)const{
        const unsigned offset=a-0x4000;
        if(type_==2)return std::size_t(ctrl_[0]&7)*0x4000+offset;
        if(ctrl_[4]&1)return offset;
        const unsigned window=offset>>13, bank=(ctrl_[dma?2:1]>>(4*window))&15;
        // Read-offset bits force address A8 on the corresponding page's
        // read path. They do not alter SALLY writes (A7800 reference).
        const unsigned rof=writing?0:((ctrl_[0]>>window)&1)*0x100;
        return std::size_t(bank)*0x2000+((offset&0x1fff)|rof);
    }
    unsigned type_=1;
    std::array<uint8_t,5> ctrl_{};
    std::array<uint8_t,128*1024> ram_{};
    Pokey pokey_;
    Ym2151 ym_;
};
}
