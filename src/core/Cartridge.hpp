#pragma once
#include "Pokey.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace cipher7800 {

struct CartridgeInfo {
    bool hasA78Header = false;
    uint8_t headerVersion = 0;
    uint16_t legacyCartType = 0;
    uint8_t mapperV4 = 0;
    uint8_t mapperOptionsV4 = 0;
    uint16_t audioV4 = 0;
    uint16_t interruptV4 = 0;
    uint8_t passthrough = 0;
    uint8_t controller1 = 1;
    uint8_t controller2 = 1;
    bool pal = false;
    bool souperExactPayload = false;
    bool legacyActivisionCandidate = false;
    bool legacySupergameRamCandidate = false;
    bool legacyMissingSupergameFlag = false;
    bool legacyMissingRamFlag = false;
    bool legacyConflictingActivisionRam = false;
    bool legacyPokey450Candidate = false;
    bool legacyPokeyWriteOnlyCandidate = false;
    bool legacyPokeyVectorConflict = false;
    bool legacyXmLinearPokeyConflict = false;
    bool legacyLinearPokeyConflict = false;
    bool legacyMissingLinearRamFlag = false;
    bool legacyErasedTrailingBank = false;
    bool legacyZeroPadded16K = false;
    bool legacyExtraRomLast = false;
    bool legacyLinearTrailingEight = false;
    std::string title;
    std::size_t romBytes = 0;
    std::string warning;
};

class Cartridge {
public:
    bool load(const std::filesystem::path& path, std::string& error);
    bool loadMemory(const uint8_t* data,std::size_t size,const std::string& label,std::string& error);
    void unload();
    bool loaded() const { return !bytes_.empty(); }
    const CartridgeInfo& info() const { return info_; }
    const std::vector<uint8_t>& bytes() const { return bytes_; }
    const std::filesystem::path& path() const { return path_; }
    // ROM-only and narrowly supported standard bank configurations.
    // Unsupported declared audio/co-processors are rejected. SOUPER memory-only
    // support explicitly warns that its separate BupChip audio is absent.
    uint8_t readLinear(uint16_t address) const;
    uint8_t read(uint16_t address, bool dma=false) const;
    bool bankset() const;
    bool souper() const;
    bool banksetExtended() const;
    bool pokeyWriteOnly4000() const;
    void write(uint16_t address, uint8_t value);
    void resetMapping();
    // Header-only (0), explicit fixed bank (1), or legacy compatibility (2).
    // Legacy mode resolves older ambiguous 64/128K headers uniformly; it
    // is a selectable mapping policy, not proof of the physical board.
    void setBank6Policy(unsigned mode){if(mode<=2)bank6Policy_=mode;}
    unsigned bank6Policy()const{return bank6Policy_;}
    void setForceFixedBank6(bool enabled){setBank6Policy(enabled?1:0);}
    bool forceFixedBank6()const{return bank6Policy_==1;}
    bool pokeyAt4000() const;
    Pokey* pokeyAt(uint16_t address);
    const Pokey* pokeyAt(uint16_t address) const;
    bool hasSecondPokey() const {return info_.hasA78Header && info_.headerVersion>=4 && (info_.audioV4&7u)==3u;}
    bool hasCovox()const{return info_.hasA78Header && info_.headerVersion>=4 && (info_.audioV4&16u)!=0;}
    bool hasYm2151()const{return info_.hasA78Header && (info_.headerVersion>=4 ? (info_.audioV4&8u)!=0 : (info_.legacyCartType&0x0800u)!=0);}
    // Return A78 interrupt bits 0/1 for currently asserted explicitly
    // wired cartridge POKEYs. A lone $440 chip uses pokey_ internally,
    // but its electrical header identity is still POKEY 2 (bit 1).
    uint8_t pokeyIrqMask()const{
        if(!info_.hasA78Header||info_.headerVersion<4)return 0;
        const unsigned audio=info_.audioV4&7u;
        uint8_t mask=0;
        if(audio==1){if(pokey_.irqActive())mask=2;}
        else if(audio>=2&&audio<=5){
            if(pokey_.irqActive())mask|=1;
            if(audio==3&&pokey2_.irqActive())mask|=2;
        }
        return uint8_t(mask&info_.interruptV4);
    }
    bool ymIrqWired()const{return hasYm2151() && info_.headerVersion>=4 && (info_.interruptV4&4u)!=0;}
    bool requestsXm()const{return info_.hasA78Header && (info_.passthrough&1u)!=0;}
    Pokey& secondPokey(){return pokey2_;}
    Pokey& pokey(){return pokey_;}
    const Pokey& pokey() const{return pokey_;}
    bool supergame() const;
    bool activision() const;
    bool absolute() const;
    bool supportedMapper() const;
    uint8_t selectedBank() const { return selectedBank_; }
private:
    CartridgeInfo info_{};
    std::vector<uint8_t> bytes_;
    std::filesystem::path path_;
    uint8_t selectedBank_ = 0;
    unsigned bank6Policy_ = 2;
    Pokey pokey_;
    Pokey pokey2_;
    std::array<uint8_t,0x8000> cartRam_{};
    uint8_t souperMode_=0;
    std::array<uint8_t,2> souperChr_{},souperPage_{};
    unsigned souperRamIndex(uint16_t address) const;
};
}
