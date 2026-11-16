#include "Cartridge.hpp"
#include "RomZip.hpp"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <cctype>
#include <limits>

namespace fs=std::filesystem;
namespace cipher7800 {
namespace {
constexpr std::size_t MaxRom = 8u*1024u*1024u;
bool isA78(const std::vector<uint8_t>& b) {
    static constexpr char magic[]="ATARI7800";
    return b.size()>=128 && std::equal(magic,magic+9,b.begin()+1);
}
}
bool Cartridge::load(const fs::path& path,std::string& error) {
    // ZIP support lives in the portable core, so GUI, CLI and other frontends
    // share precisely the same selection and integrity checks.
    std::string extension=path.extension().string();
    std::transform(extension.begin(),extension.end(),extension.begin(),
                   [](unsigned char c){return char(std::tolower(c));});
    if(extension==".zip"){
        std::vector<uint8_t> rom;
        std::string entryLabel;
        if(!readRomFromZip(path,rom,entryLabel,error))return false;
        return loadMemory(rom.data(),rom.size(),entryLabel,error);
    }
    std::error_code ec;
    const auto size=fs::file_size(path,ec);
    if(ec || !size || size>MaxRom+128) { error="ROM is missing, empty, or exceeds the 8 MiB safety limit."; return false; }
    std::ifstream f(path,std::ios::binary);
    if(!f) { error="Could not open ROM file."; return false; }
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(f),std::istreambuf_iterator<char>()};
    if(f.bad() || data.size()!=size) {error="Could not completely read ROM file.";return false;}
    return loadMemory(data.data(),data.size(),path.filename().string(),error);
}
bool Cartridge::loadMemory(const uint8_t* src,std::size_t len,const std::string& label,std::string& error){
    if(!src || !len || len>MaxRom+128){error="Invalid ROM data pointer or size";return false;}
    std::vector<uint8_t> data(src,src+len);
    CartridgeInfo next{};
    if(isA78(data)) {
        next.hasA78Header=true; next.headerVersion=data[0];
        next.title=std::string(reinterpret_cast<const char*>(data.data()+17),32);
        const auto nul=next.title.find(char(0));
        if(nul!=std::string::npos)next.title.resize(nul);
        const auto nonspace=next.title.find_last_not_of(" ");
        if(nonspace==std::string::npos)next.title.clear();
        else next.title.resize(nonspace+1);
        const uint32_t stated=(uint32_t(data[49])<<24)|(uint32_t(data[50])<<16)|(uint32_t(data[51])<<8)|data[52];
        next.legacyCartType=(uint16_t(data[53])<<8)|data[54];
        next.controller1=data[55]; next.controller2=data[56]; next.pal=(data[57]&1)!=0;
        if(next.headerVersion>=4) {
            next.mapperV4=data[64]; next.mapperOptionsV4=data[65];
            next.audioV4=uint16_t(data[66]) | (uint16_t(data[67])<<8);
        }
        if(stated && stated!=data.size()-128) next.warning="A78 header ROM-size field disagrees with actual payload; using file length.";
        data.erase(data.begin(),data.begin()+128);
    } else {
        next.warning="Headerless ROM: mapper, controller type and region need later detection.";
    }
    if(data.empty() || data.size()>MaxRom) {error="ROM payload is empty or too large.";return false;}
    next.romBytes=data.size();
    if(next.title.empty()) next.title=label;
    bytes_=std::move(data); info_=std::move(next); path_=label; resetMapping();error.clear();return true;
}
void Cartridge::unload(){bytes_.clear();path_.clear();info_=CartridgeInfo{};resetMapping();}
uint8_t Cartridge::readLinear(uint16_t a) const {
    if(bytes_.empty() || a<0x4000) return 0xff;
    // Linear view only: right-align a <=48 KiB payload inside $4000-$FFFF.
    // Larger/banked cartridges cannot be accurately resolved here.
    if(bytes_.size()>0xc000) return 0xff;
    const size_t base=0x10000-bytes_.size();
    return size_t(a)>=base ? bytes_[size_t(a)-base] : 0xff;
}
}

namespace cipher7800 {
// The v4 mapper/options override the legacy type field when present.
// An unsupported board must never be marked "supported" merely because
// the CPU can fetch a plausible reset vector from its fixed ROM window.
bool Cartridge::pokeyAt4000() const {
    return info_.hasA78Header && (info_.headerVersion>=4
        ? info_.audioV4==5u : (info_.legacyCartType&1u)!=0);
}
const Pokey* Cartridge::pokeyAt(uint16_t address) const {
    if(!info_.hasA78Header)return nullptr;
    if(info_.headerVersion<4){
        const uint16_t type=info_.legacyCartType;
        // Legacy POKEY@4000 has its 16 registers mirrored across all 16KiB.
        if((type&1u) && address>=0x4000 && address<0x8000)return &pokey_;
        if((type&0x0040u) && address>=0x0450 && address<0x0460)return &pokey_;
        if((type&0x0400u) && address>=0x0440 && address<0x0450)return &pokey_;
        if((type&0x8000u) && address>=0x0800 && address<0x0810)return &pokey_;
        return nullptr;
    }
    const auto audio=info_.audioV4;
    switch(audio){
        case 1: return address>=0x0440 && address<0x0450 ? &pokey_ : nullptr;
        case 2: return address>=0x0450 && address<0x0460 ? &pokey_ : nullptr;
        case 3: return address>=0x0440 && address<0x0450 ? &pokey2_ :
                       address>=0x0450 && address<0x0460 ? &pokey_ : nullptr;
        case 4: return address>=0x0800 && address<0x0810 ? &pokey_ : nullptr;
        case 5: return address>=0x4000 && address<0x8000 ? &pokey_ : nullptr;
        default:return nullptr;
    }
}
Pokey* Cartridge::pokeyAt(uint16_t address){
    return const_cast<Pokey*>(static_cast<const Cartridge*>(this)->pokeyAt(address));
}
bool Cartridge::activision() const {
    return info_.hasA78Header && (info_.headerVersion>=4 ?
        info_.mapperV4==2 : (info_.legacyCartType&0x0100u)!=0);
}
bool Cartridge::absolute() const {
    return info_.hasA78Header && (info_.headerVersion>=4 ?
        info_.mapperV4==3 : (info_.legacyCartType&0x0200u)!=0);
}
bool Cartridge::supergame() const {
    return info_.hasA78Header && (info_.headerVersion>=4
        ? info_.mapperV4==1 : (info_.legacyCartType&2)!=0);
}
namespace {
uint8_t mappingOption(const CartridgeInfo& inf){
    if(inf.headerVersion>=4) return uint8_t(inf.mapperOptionsV4&0x7fu);
    if(inf.legacyCartType&4u) return 1; // SuperGame 16K RAM at $4000
    if(inf.legacyCartType&8u) return 4; // extra physical 16K ROM at $4000
    if(inf.legacyCartType&16u) return 5; // previous-to-last ROM bank at $4000
    return 0;
}
}
bool Cartridge::supportedMapper() const {
    if(bytes_.empty())return false;
    if(!info_.hasA78Header)return bytes_.size()<=0xc000;
    const unsigned opt=mappingOption(info_);
    if(info_.headerVersion>=4){
        // Banksets/POKEY/other audio, XM, EXRAM variants are not emulated.
        if(info_.mapperV4>3 || info_.mapperOptionsV4&0x80u ||
           (info_.audioV4>5))return false;
        if(activision() || absolute())
            return opt==0 && bytes_.size()==(activision()?0x20000u:0x10000u);
        if(info_.mapperV4==0){
            return (opt==0 && bytes_.size()<=0xc000) ||
                   (opt==1 && bytes_.size()==0x8000);
        }
        if(opt!=0 && opt!=1 && opt!=4 && opt!=5)return false;
    }else{
        // Only the ROM, SuperGame, 16K RAM and fixed ROM banking bits.
        // Reject unsupported audio instead of falsely reporting success.
        // POKEY physical placement is encoded by bit 0, 6, 10 or 15.
        // Reject exotic boards (Activision/Absolute, Bankset, etc.) and
        // combinations containing multiple POKEYs that lack a known layout.
        constexpr uint16_t pokeyMask=0x8441u;
        if(activision() || absolute()){
            // Legacy header producers sometimes retain SuperGame bit 1
            // alongside the actual PCB mapper. Hardware decode follows
            // the explicit Activision/Absolute bit instead of mixing boards.
            const uint16_t boardMask=activision()?0x0102u:0x0202u;
            const uint16_t type=info_.legacyCartType;
            const uint16_t audio=uint16_t(type&pokeyMask);
            if(type & uint16_t(~(boardMask|pokeyMask)))return false;
            if(audio && (audio&(audio-1u)))return false;
            return bytes_.size()==(activision()?0x20000u:0x10000u);
        }
        if(info_.legacyCartType & ~uint16_t(0x001eu|pokeyMask))return false;
        const unsigned pokeyBits=unsigned(info_.legacyCartType&pokeyMask);
        if(pokeyBits && (pokeyBits & (pokeyBits-1u)))return false;
        if((info_.legacyCartType & 0x001cu) &&
           ((info_.legacyCartType & 0x001cu) & ((info_.legacyCartType & 0x001cu)-1)))return false;
        if(!supergame())return (opt==0 && bytes_.size()<=0xc000) ||
                               (opt==4 && bytes_.size()==0xc000);
    }
    if(!supergame())return false;
    if(opt==4) // SG + 16K dedicated ROM followed by complete switchable banks.
        return bytes_.size()==9u*0x4000u;
    return bytes_.size()%0x4000u==0 && bytes_.size()>=0x8000;
}
void Cartridge::resetMapping(){selectedBank_=0;cartRam_.fill(0);pokey_.reset();pokey2_.reset();}
uint8_t Cartridge::read(uint16_t a) const {
    if(bytes_.empty()||a<0x4000||!supportedMapper())return 0xff;
    const unsigned opt=mappingOption(info_);
    if(activision()){
        // Standard alternate-bank (AB) 128 KiB Activision board.
        // The two fixed 8 KiB halves of banks 6/7 are deliberately
        // arranged in the documented swapped order; $A000-$DFFF
        // selects one complete 16 KiB bank by write to $FF80-$FF87.
        if(a<0x6000)return bytes_[6u*0x4000u+0x2000u+(a-0x4000u)];
        if(a<0x8000)return bytes_[6u*0x4000u+(a-0x6000u)];
        if(a<0xa000)return bytes_[7u*0x4000u+0x2000u+(a-0x8000u)];
        if(a<0xe000)return bytes_[unsigned(selectedBank_&7u)*0x4000u+(a-0xa000u)];
        return bytes_[7u*0x4000u+(a-0xe000u)];
    }
    if(absolute()){
        if(a<0x8000)return bytes_[unsigned(selectedBank_&1u)*0x4000u+(a-0x4000u)];
        return bytes_[0x8000u+(a-0x8000u)];
    }
    if(!supergame()){
        if(opt==1 && a<0x8000)return cartRam_[a-0x4000];
        return readLinear(a);
    }
    const unsigned n=unsigned(bytes_.size()/0x4000);
    const unsigned shift=(opt==4)?1u:0u;
    const unsigned sgBanks=n-shift;
    if(a>=0xc000)return bytes_[(n-1)*0x4000+(a-0xc000)];
    if(a>=0x8000){
        // All physical banks, including the bank otherwise fixed at $C000,
        // can be selected into the $8000 window. A reduced-size board
        // mirrors the address lines across its installed 16K banks.
        const unsigned bank=unsigned(selectedBank_) % sgBanks;
        return bytes_[(shift+bank)*0x4000+(a-0x8000)];
    }
    if(opt==1)return cartRam_[a-0x4000];
    if(opt==4)return bytes_[a-0x4000];
    if(opt==5)return bytes_[(n-2)*0x4000+(a-0x4000)];
    // Manual PCB override for ambiguous legacy plain-SuperGame headers.
    // No automatic title detection: real opt==0 boards may leave this area
    // unmapped. Never shadow a declared POKEY at $4000.
    if(opt==0 && forceFixedBank6_ && !pokeyAt4000() && n>=2)
        return bytes_[(n-2u)*0x4000u+(a-0x4000u)];
    return 0xff;
}
void Cartridge::write(uint16_t a,uint8_t v){
    if(!loaded()||!supportedMapper())return;
    const unsigned opt=mappingOption(info_);
    if(activision()){if(a>=0xff80u&&a<=0xff87u)selectedBank_=uint8_t(a&7u);return;}
    if(absolute()){if(a>=0x8000u&&a<0xc000u&&(v==1u||v==2u))selectedBank_=uint8_t(v-1u);return;}
    if(supergame() && a>=0x8000 && a<0xc000){selectedBank_=v&7u;return;}
    if(a>=0x4000 && a<0x8000 && opt==1)cartRam_[a-0x4000]=v;
}
}
