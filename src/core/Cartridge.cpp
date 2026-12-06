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
    bool declaredSizeMatches=false;
    uint32_t declaredLength=0;
    if(isA78(data)) {
        next.hasA78Header=true; next.headerVersion=data[0];
        next.title=std::string(reinterpret_cast<const char*>(data.data()+17),32);
        const auto nul=next.title.find(char(0));
        if(nul!=std::string::npos)next.title.resize(nul);
        const auto nonspace=next.title.find_last_not_of(" ");
        if(nonspace==std::string::npos)next.title.clear();
        else next.title.resize(nonspace+1);
        const uint32_t stated=(uint32_t(data[49])<<24)|(uint32_t(data[50])<<16)|(uint32_t(data[51])<<8)|data[52];
        declaredLength=stated;
        declaredSizeMatches=stated==data.size()-128;
        next.legacyCartType=(uint16_t(data[53])<<8)|data[54];
        next.passthrough=data[63];
        next.controller1=data[55]; next.controller2=data[56]; next.pal=(data[57]&1)!=0;
        if(next.headerVersion>=4) {
            next.mapperV4=data[64]; next.mapperOptionsV4=data[65];
            next.audioV4=(uint16_t(data[66])<<8) | uint16_t(data[67]);
            next.interruptV4=(uint16_t(data[68])<<8) | uint16_t(data[69]);
        }
        // Legacy signing tools sometimes append a second signature block
        // instead of replacing the existing 128-byte footer. Only accept
        // the declared bank geometry if BOTH footers have identical startup
        // flags/vectors and the declared payload's reset entry is outside
        // the signature area. Never replace signature bytes or bypass BIOS.
        const bool sgGeometry=stated==0x8000u||stated==0x10000u||stated==0x20000u||stated==0x40000u||stated==0x80000u;
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        const bool appendedFooter=next.headerVersion<=2 && (next.legacyCartType&2u) && sgGeometry &&
            data.size()==size_t(stated)+256u && reset>=0xc000u && reset<0xff80u &&
            (data[data.size()-7]&0x0bu)==3u &&
            std::equal(data.end()-8,data.end(),data.end()-136);
        if(appendedFooter){
            next.warning="Legacy A78 container has an additional signature footer with identical startup flags/vectors; using the declared original payload.";
            data.resize(data.size()-128);
        }else if(stated && stated!=data.size()-128) next.warning="A78 header ROM-size field disagrees with actual payload; using file length.";
        data.erase(data.begin(),data.begin()+128);
    } else {
        next.warning="Headerless ROM: mapper, controller type and region need later detection.";
    }
    if(data.empty() || data.size()>MaxRom) {error="ROM payload is empty or too large.";return false;}
    // Some legacy headers assert both mutually exclusive board flags.
    // Their physical ROM geometries are disjoint: AB is 128 KiB and
    // Absolute 64 KiB. Retain the original flags, record the ambiguity,
    // and resolve only an exact supported geometry (no title/hash match).
    if(next.hasA78Header && next.headerVersion<4 && (next.legacyCartType&0x0300u)==0x0300u &&
        (data.size()==0x10000u||data.size()==0x20000u)){
        if(!next.warning.empty())next.warning+=' ';
        next.warning+="Conflicting legacy AB/Absolute flags; exact ROM geometry selects the board.";
    }
    // Old header producers occasionally wrote the wrong board flag. The
    // alternate Activision dump layout places its fixed vectors halfway
    // through the final 16K bank. Require an invalid conventional reset,
    // a native cartridge footer, a plausible alternate reset address and
    // non-padding at that address. This is a selectable structural inference,
    // not a hash/title override or a claim about arbitrary malformed dumps.
    if(next.hasA78Header && next.headerVersion<=2 && next.legacyCartType==2 && data.size()==0x20000u){
        const auto vectorAt=[&](size_t end){return unsigned(data[end-4])|(unsigned(data[end-3])<<8);};
        const unsigned conventional=vectorAt(data.size()), alternate=vectorAt(data.size()-0x2000u);
        if((conventional<0x4000u||conventional==0xffffu) && alternate>=0xe000u&&alternate<0xff80u &&
            (data[data.size()-0x2000u-7]&0x0bu)==3u){
            const uint8_t op=data[data.size()-0x4000u+alternate-0xe000u];
            next.legacyActivisionCandidate=op!=0 && op!=0xff;
        }
        if(next.legacyActivisionCandidate){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy SuperGame header conflicts with fixed vectors; Activision layout candidate (legacy auto mode).";}
    }
    // A large, exact power-of-two legacy image explicitly declaring RAM
    // cannot fit the linear window. Infer the missing SuperGame select bit
    // only for standard 64/128/256/512 KiB RAM board geometries.
    if(next.hasA78Header && next.headerVersion<=2 && next.legacyCartType==4 &&
        (data.size()==0x10000u||data.size()==0x20000u||data.size()==0x40000u||data.size()==0x80000u)){
        next.legacySupergameRamCandidate=true;
        if(!next.warning.empty())next.warning+=' ';
        next.warning+="Legacy RAM-only header exceeds linear ROM capacity; SuperGame RAM candidate (legacy auto mode).";
    }
    // Legacy metadata may declare an impossibly large linear image.
    // Only infer ordinary SuperGame on exact supported geometries, with a
    // native footer, a plausible fixed reset vector, repeated explicit
    // bank-select stores and an immediate valid bank number. This is a
    // compatibility policy, not physical PCB detection or a title table.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0 && declaredSizeMatches &&
       (data.size()==0x10000u||data.size()==0x20000u||data.size()==0x40000u||data.size()==0x80000u)){
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        if(reset>=0xc000u&&reset<0xff80u&&(data[data.size()-7]&0x0bu)==3u){
            const unsigned opcode=data[data.size()-0x4000u+reset-0xc000u];
            unsigned selects=0;bool immediate=false;
            for(size_t i=data.size()-0x4000u;i+2<data.size()-128;++i){
                if(data[i]==0x8d&&data[i+1]==0&&data[i+2]==0x80){
                    ++selects;
                    if(i>=data.size()-0x4000u+2 && data[i-2]==0xa9 && data[i-1]<data.size()/0x4000u)immediate=true;
                }
            }
            next.legacyMissingSupergameFlag=opcode!=0&&opcode!=0xff&&selects>=2&&immediate;
        }
        if(next.legacyMissingSupergameFlag){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy linear descriptor exceeds address space; fixed-bank vector and bank-select stores suggest SuperGame (legacy auto mode).";}
    }
    // A legacy SuperGame descriptor can omit its cartridge SRAM bit.
    // Require repeated absolute loads AND stores to multiple distinct
    // addresses, with a read-modify-write to at least one of them, in
    // the fixed program bank. This is a conservative metadata inference
    // (not disassembly or a verified PCB identity); strict/forced modes
    // and all explicitly described boards remain authoritative.
    if(next.hasA78Header && next.headerVersion<=2 && next.legacyCartType==2 &&
       (data.size()==0x10000u || data.size()==0x20000u) && !next.legacyActivisionCandidate){
        std::array<uint8_t,0x4000> reads{},writes{},rmw{};
        for(size_t i=data.size()-0x4000;i+2<data.size()-128;++i){
            if(data[i+2]<0x40||data[i+2]>=0x80)continue;
            const unsigned a=(unsigned(data[i+2]-0x40)<<8)|data[i+1];
            auto inc=[](uint8_t& n){if(n<2)++n;};
            switch(data[i]){
                case 0xad:case 0xae:case 0xac:inc(reads[a]);break;
                case 0x8d:case 0x8e:case 0x8c:inc(writes[a]);break;
                case 0xee:case 0xce:case 0x0e:case 0x4e:case 0x2e:case 0x6e:rmw[a]=1;break;
                default:break;
            }
        }
        unsigned pairs=0;bool modified=false;
        for(unsigned a=0;a<reads.size();++a)if(reads[a]>=2&&writes[a]>=2){++pairs;modified|=rmw[a]!=0;}
        next.legacyMissingRamFlag=pairs>=2&&modified;
        if(next.legacyMissingRamFlag){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy SuperGame header may omit SRAM; repeated fixed-bank absolute read/write/RMW operands suggest cartridge RAM (legacy auto mode).";}
    }
    // Legacy headers may combine two incompatible bank selectors. A
    // conventional fixed-bank footer plus an erased AB footer and repeated
    // fixed-bank SRAM accesses provides evidence for SG+RAM rather than AB.
    // Preserve the original header, audio flags, and explicit strict policy.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       (next.legacyCartType&0x03beu)==0x0102u && declaredSizeMatches && data.size()==0x20000u){
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        const bool erasedAB=std::all_of(data.end()-0x2008,data.end()-0x2000,[](uint8_t v){return v==0xff;});
        if(erasedAB && reset>=0xc000u && reset<0xff80u && (data[data.size()-7]&0x0bu)==3u &&
           data[data.size()-0x4000u+reset-0xc000u]!=0xff){
            std::array<uint8_t,0x4000> reads{},writes{},rmw{};
            for(size_t i=data.size()-0x4000;i+2<data.size()-128;++i){
                if(data[i+2]<0x40||data[i+2]>=0x80)continue;
                const unsigned a=(unsigned(data[i+2]-0x40)<<8)|data[i+1];
                switch(data[i]){
                    case 0xad:case 0xae:case 0xac:if(reads[a]<2)++reads[a];break;
                    case 0x8d:case 0x8e:case 0x8c:if(writes[a]<2)++writes[a];break;
                    case 0xee:case 0xce:case 0x0e:case 0x4e:case 0x2e:case 0x6e:rmw[a]=1;break;
                    default:break;
                }
            }
            unsigned pairs=0,modified=0;
            for(unsigned a=0;a<reads.size();++a)if(reads[a]>=2&&writes[a]>=2){++pairs;modified+=rmw[a];}
            next.legacyConflictingActivisionRam=pairs>=4&&modified>=2;
        }
        if(next.legacyConflictingActivisionRam){if(!next.warning.empty())next.warning+=' ';next.warning+="Conflicting legacy AB/SuperGame flags, erased AB vectors and repeated SRAM operands suggest SuperGame RAM (legacy auto mode).";}
    }
    // A legacy linear 32 KiB image can omit its 16 KiB SRAM flag.
    // Require a full unrolled page-clear sequence covering all 64 pages
    // and explicit MARIA display-list pointer setup into that window.
    // This is deliberately conservative; modern/strict maps never infer it.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0 && declaredSizeMatches && data.size()==0x8000u){
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        if(reset>=0x8000u&&reset<0xff80u&&(data[data.size()-7]&0x0bu)==3u &&
           data[reset-0x8000u]!=0 && data[reset-0x8000u]!=0xff){
            bool fullClear=false,ramDll=false;
            const size_t end=data.size()-128u;
            for(size_t i=0;i+192u<=end&&!fullClear;++i){
                if(data[i]!=0x9d||data[i+1]!=0||data[i+2]!=0x40)continue;
                unsigned page=0;
                for(;page<64u;++page){
                    const size_t j=i+page*3u;
                    if(data[j]!=0x9d||data[j+1]!=0||data[j+2]!=0x40u+page)break;
                }
                fullClear=page==64u;
            }
            for(size_t i=0;i+8u<=end&&!ramDll;++i){
                // LDA #low; STA DPPL; LDA #high; STA DPPH.
                ramDll=data[i]==0xa9&&data[i+2]==0x85&&data[i+3]==0x30&&
                       data[i+4]==0xa9&&data[i+5]>=0x40&&data[i+5]<0x80&&
                       data[i+6]==0x85&&data[i+7]==0x2c;
            }
            next.legacyMissingLinearRamFlag=fullClear&&ramDll;
        }
        if(next.legacyMissingLinearRamFlag){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy linear header omits SRAM; full 16 KiB page clears and MARIA DLL pointer indicate cartridge RAM (legacy auto mode).";}
    }
    // A legacy linear 32 KiB cart may declare POKEY@4000, RAM and
    // extra ROM simultaneously. These three decodes cannot occupy the
    // same 16 KiB window on the supported board. Require exact declared
    // geometry, a valid native reset entry, writes to SKCTL and AUDCTL,
    // and writes to multiple audio registers before preferring POKEY.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0x000du && declaredSizeMatches && data.size()==0x8000u){
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        if(reset>=0x8000u&&reset<0xff80u&&(data[data.size()-7]&0x0bu)==3u){
            const unsigned opcode=data[reset-0x8000u];
            uint16_t stores=0;
            for(size_t i=0;i+2<data.size()-128;++i){
                if((data[i]==0x8d||data[i]==0x8e||data[i]==0x8c)&&data[i+2]==0x40&&data[i+1]<16u)
                    stores|=uint16_t(1u<<data[i+1]);
            }
            unsigned audioRegs=0;for(unsigned j=0;j<8;++j)audioRegs+=(stores>>j)&1u;
            next.legacyLinearPokeyConflict=opcode!=0&&opcode!=0xff&&(stores&0x8100u)==0x8100u&&audioRegs>=3;
        }
        if(next.legacyLinearPokeyConflict){if(!next.warning.empty())next.warning+=' ';next.warning+="Conflicting legacy linear RAM/ROM/POKEY flags; exact 32 KiB payload and repeated POKEY register stores suggest POKEY-only expansion (legacy auto mode).";}
    }
    // On old headers POKEY@4000 is sometimes set even though the ROM
    // physically occupies the full $4000 window. Select a non-overlapping
    // $0450 POKEY only when the actual program contains explicit indexed
    // register writes there plus SKCTL initialization or paired writes to
    // both locations. This is a structural compatibility inference, not
    // a database or a change to explicit modern board descriptors.
    if(next.hasA78Header&&next.headerVersion<=2&&
       ((next.legacyCartType==1&&data.size()==0xc000u)||
        (next.legacyCartType==0x0bu&&data.size()>=0xc000u&&data.size()%0x4000u==0))){
        bool block450=false,init450=false,paired=false;
        for(size_t i=0;i+2<data.size();++i){
            const auto op=data[i];
            const bool indexStore=op==0x9d||op==0x99;
            if(indexStore&&data[i+1]==0x50&&data[i+2]==0x04){
                block450=true;
                if(i>=3&&data[i-3]==op&&data[i-2]==0&&data[i-1]==0x40)paired=true;
                if(i+5<data.size()&&data[i+3]==op&&data[i+4]==0&&data[i+5]==0x40)paired=true;
            }
            if((op==0x8d||op==0x8e||op==0x8c)&&data[i+1]==0x5f&&data[i+2]==0x04)init450=true;
        }
        // A second documented detection method uses the POKEY pot scan
        // rather than writing its audio registers. Require an explicit
        // expansion POKEY-enable store, a POTGO strobe, indexed POT reads,
        // and a check for the slow-scan timeout at the $0450 base. This
        // restores the conflicting ROM window without claiming full XM
        // RAM, FM, or high-score hardware support.
        bool enable450=false,read450=false,potGo450=false,potCheck450=false;
        const unsigned reset=unsigned(data[data.size()-4])|(unsigned(data[data.size()-3])<<8);
        const bool geometry=declaredSizeMatches && reset>=0xc000u&&reset<0xff80u &&
            (data[data.size()-7]&0x0bu)==3u &&
            (next.legacyCartType==1 || data.size()==0xc000u || data.size()==0x14000u || data.size()==0x24000u || data.size()==0x44000u || data.size()==0x84000u);
        if(geometry){
            for(size_t i=data.size()-0x4000u;i+4<data.size()-128;++i){
                if(data[i]==0xa9&&(data[i+1]&0x10u)&&data[i+2]==0x8d&&data[i+3]==0x70&&data[i+4]==4)enable450=true;
                if((data[i]==0xbd||data[i]==0xb9)&&data[i+1]==0x50&&data[i+2]==4)read450=true;
                if((data[i]==0x8d||data[i]==0x8e||data[i]==0x8c)&&data[i+1]==0x5b&&data[i+2]==4)potGo450=true;
                if(data[i]==0xad&&data[i+1]>=0x50&&data[i+1]<0x58&&data[i+2]==4&&data[i+3]==0xc9&&data[i+4]==0xe4)potCheck450=true;
            }
        }
        next.legacyPokey450Candidate=(block450&&(init450||paired))||(enable450&&read450&&potGo450&&potCheck450);
        // A conflicting ROM+POKEY@4000 descriptor may represent a split
        // read/write decode: ROM reads, audio writes. Legacy compatibility
        // policy only; do not treat this as an explicit XM board descriptor.
        bool skctl4000=false; unsigned block4000=0; bool read4000=false;
        if(geometry && enable450 && !next.legacyPokey450Candidate){
            for(size_t i=data.size()-0x4000u;i+4<data.size()-128;++i){
                if(data[i]==0xa9&&data[i+1]==3&&data[i+2]==0x8d&&data[i+3]==0x0f&&data[i+4]==0x40)skctl4000=true;
                if((data[i]==0x9d||data[i]==0x99)&&data[i+1]==0&&data[i+2]==0x40)++block4000;
                if((data[i]==0xbd||data[i]==0xb9)&&data[i+1]==0&&data[i+2]==0x40)read4000=true;
            }
        }
        next.legacyPokeyWriteOnlyCandidate=geometry&&enable450&&skctl4000&&block4000>=2&&!read4000&&!next.legacyPokey450Candidate;
        if(next.legacyPokeyWriteOnlyCandidate){if(!next.warning.empty())next.warning+=' ';next.warning+="Conflicting legacy ROM/POKEY@4000 metadata; explicit expansion and POKEY initialization suggest split read/write decode (legacy auto mode).";}
        if(next.legacyPokey450Candidate){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy POKEY@4000 conflicts with ROM geometry; explicit $0450 audio or detection accesses suggest alternate audio placement (legacy auto mode).";}
    }
    // A mirrored read-decoded POKEY at $4000 cannot supply executable
    // reset and IRQ/NMI handlers from that same window. In legacy auto
    // mode only, recognize an exact 48 KiB linear image whose three
    // vectors all point to real startup/interrupt code in that window.
    // Do not infer this from a single reset address or modern metadata.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==1 && declaredSizeMatches && data.size()==0xc000u &&
       !next.legacyPokey450Candidate && !next.legacyPokeyWriteOnlyCandidate &&
       (data[data.size()-7]&0x0bu)==3u){
        const auto vectorAt=[&](size_t offset){return unsigned(data[data.size()-offset])|(unsigned(data[data.size()-offset+1])<<8);};
        const unsigned reset=vectorAt(4), nmi=vectorAt(6), irq=vectorAt(2);
        const auto inWindow=[](unsigned a){return a>=0x4000u&&a<0x8000u;};
        if(inWindow(reset)&&inWindow(nmi)&&inWindow(irq)&&reset<0x7ffau){
            const size_t r=reset-0x4000u;
            // SEI, CLD, LDA #native lock, STA INPTCTRL establishes
            // that these bytes are startup code rather than padding.
            const bool nativeStartup=data[r]==0x78&&data[r+1]==0xd8&&data[r+2]==0xa9&&
                data[r+3]==7&&data[r+4]==0x85&&data[r+5]==1;
            const auto plausible=[&](unsigned a){const auto op=data[a-0x4000u];return op!=0&&op!=0xff;};
            next.legacyPokeyVectorConflict=nativeStartup&&plausible(nmi)&&plausible(irq);
        }
        if(next.legacyPokeyVectorConflict){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy POKEY read window conflicts with all three native vectors; linear ROM decode selected in legacy auto mode.";}
    }
    // Some early 48 KiB XM images retain the old generic POKEY bit even
    // though the ROM occupies $4000-$FFFF. That bit now denotes a physical
    // read-decoded cartridge POKEY, which would hide signed ROM and graphics.
    // Only interpret the conflict in legacy Auto: require the explicit XM
    // request, exact linear geometry, a full-window native footer, meaningful
    // lower-bank contents and plausible native vectors. Earlier, more specific
    // read/write or alternative-audio inferences take precedence. Never use
    // the BIOS verdict, signature validity, title or ROM hash as a selector.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==1 && (next.passthrough&1u) && declaredSizeMatches &&
       data.size()==0xc000u && !next.legacyPokey450Candidate &&
       !next.legacyPokeyWriteOnlyCandidate && !next.legacyPokeyVectorConflict &&
       (data[data.size()-8]&0xf1u)==0xf1u && (data[data.size()-7]&0xfbu)==0x43u &&
       !std::all_of(data.begin(),data.begin()+0x4000u,[&](uint8_t b){return b==data.front();})){
        const auto vectorAt=[&](size_t offset){return unsigned(data[data.size()-offset])|(unsigned(data[data.size()-offset+1])<<8);};
        const auto plausible=[&](unsigned a){return a>=0x4000u&&a<0xff80u&&data[a-0x4000u]!=0&&data[a-0x4000u]!=0xff;};
        next.legacyXmLinearPokeyConflict=plausible(vectorAt(4))&&plausible(vectorAt(6))&&plausible(vectorAt(2));
        if(next.legacyXmLinearPokeyConflict){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy XM full-window ROM conflicts with cartridge POKEY@4000 metadata; linear ROM and expansion-only audio selected in legacy auto mode.";}
    }
    // A legacy linear 32 KiB descriptor sometimes contains an extra erased
    // 16 KiB bank. Keep the original bytes and only select the declared
    // mapping in Auto when the entire extra bank is erased and all native
    // vectors identify non-padding code in the declared payload.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0 && data.size()==0xc000u &&
       !declaredSizeMatches && declaredLength==0x8000u &&
       std::all_of(data.begin()+0x8000u,data.end(),[](uint8_t v){return v==0xff;}) &&
       (data[0x8000u-7]&0x0bu)==3u){
        const auto validVector=[&](unsigned offset){
            const unsigned a=unsigned(data[0x8000u-offset])|(unsigned(data[0x8000u-offset+1])<<8);
            return a>=0x8000u&&a<0xff80u&&data[a-0x8000u]!=0&&data[a-0x8000u]!=0xff;
        };
        next.legacyErasedTrailingBank=validVector(6)&&validVector(4)&&validVector(2);
        if(next.legacyErasedTrailingBank){if(!next.warning.empty())next.warning+=' ';next.warning+="Entire trailing bank erased; declared native 32 KiB payload selected in legacy auto mode.";}
    }
    // Some old 16 KiB native images were exported as 32 KiB files,
    // zero-padded at the end rather than right-aligned. Require exact
    // legacy linear metadata, a complete zero bank and a valid native
    // footer with all three vectors pointing into actual executable data.
    // Preserve the original payload and the strict mapping interpretation.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0 && declaredSizeMatches && data.size()==0x8000u &&
       std::all_of(data.begin()+0x4000u,data.end(),[](uint8_t v){return v==0;}) &&
       (data[0x4000u-7]&0x0bu)==3u){
        const auto validVector=[&](unsigned offset){
            const unsigned a=unsigned(data[0x4000u-offset])|(unsigned(data[0x4000u-offset+1])<<8);
            return a>=0xc000u&&a<0xff80u&&data[a-0xc000u]!=0&&data[a-0xc000u]!=0xff;
        };
        // Also require an unambiguous reset prologue: SEI, CLD, LDA
        // immediate, STA $01 (INPTCTRL). The immediate must enable MARIA.
        const unsigned reset=unsigned(data[0x4000u-4])|(unsigned(data[0x4000u-3])<<8);
        if(validVector(6)&&validVector(4)&&validVector(2)){
            const size_t r=reset-0xc000u;
            next.legacyZeroPadded16K=data[r]==0x78&&data[r+1]==0xd8&&data[r+2]==0xa9&&
                (data[r+3]&2u)&&data[r+4]==0x85&&data[r+5]==1;
        }
        if(next.legacyZeroPadded16K){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy linear image contains a native 16 KiB payload followed by an all-zero bank; right-aligning the native payload in auto mode.";}
    }
    // Some legacy EXROM containers store the dedicated 16 KiB ROM after
    // the eight SuperGame banks rather than before them. Recognize only
    // exact legacy 144 KiB geometry, an absent final footer, and a native
    // penultimate footer whose reset vector points to nonpadding code.
    // The physical mapping and original bytes (including signature) stay
    // intact; strict/forced policies and modern headers are unaffected.
    if(next.hasA78Header && next.headerVersion>=1 && next.headerVersion<=2 &&
       next.legacyCartType==0x000au && declaredSizeMatches && data.size()==0x24000u &&
       std::all_of(data.end()-8,data.end(),[](uint8_t v){return v==0;}) &&
       (data[0x20000u-7]&0x0bu)==3u){
        const unsigned reset=unsigned(data[0x20000u-4])|(unsigned(data[0x20000u-3])<<8);
        if(reset>=0xc000u&&reset<0xff80u){
            const uint8_t opcode=data[0x1c000u+reset-0xc000u];
            next.legacyExtraRomLast=opcode!=0&&opcode!=0xff;
        }
        if(next.legacyExtraRomLast){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy EXROM container places dedicated ROM last; using alternate bank ordering in auto mode.";}
    }
    // An old linear dump can have eight stray bytes following its declared
    // complete native payload. Accept only standard sizes, an original
    // native footer with a usable reset entry, and no competing native
    // footer at the physical end. Retain the bytes and the existing strict policy.
    if(next.hasA78Header&&next.headerVersion>=1&&next.headerVersion<=2&&next.legacyCartType==0&&
       (declaredLength==0x4000u||declaredLength==0x8000u||declaredLength==0xc000u)&&
       data.size()==size_t(declaredLength)+8u&&(data[declaredLength-7]&0x0bu)==3u&&
       (data[data.size()-7]&0x0bu)!=3u){
        const unsigned base=0x10000u-declaredLength;
        const unsigned reset=unsigned(data[declaredLength-4])|(unsigned(data[declaredLength-3])<<8);
        if(reset>=base&&reset<0xff80u){
            const uint8_t opcode=data[reset-base];
            next.legacyLinearTrailingEight=opcode!=0&&opcode!=0xff;
        }
        if(next.legacyLinearTrailingEight){if(!next.warning.empty())next.warning+=' ';next.warning+="Legacy linear container has eight trailing bytes after a complete native footer; using declared ROM window in auto mode.";}
    }
    if(next.hasA78Header && (next.headerVersion>=4 ? next.mapperV4==4 : (next.legacyCartType&0x1000u)!=0)){
        if(!next.warning.empty())next.warning+=' ';
        next.warning+="SOUPER: original 512 KiB memory mapper only; BupChip audio and flash variants not emulated.";
        // Do not reinterpret a malformed size field or a different board as SOUPER.
        if(!declaredSizeMatches || declaredLength!=0x80000u)next.warning+=" Invalid SOUPER payload declaration.";
    }
    next.souperExactPayload=declaredSizeMatches && declaredLength==0x80000u;
    next.romBytes=data.size();
    if(next.title.empty()) next.title=label;
    bytes_=std::move(data); info_=std::move(next); path_=label; resetMapping();error.clear();return true;
}
void Cartridge::unload(){bytes_.clear();path_.clear();info_=CartridgeInfo{};resetMapping();}
uint8_t Cartridge::readLinear(uint16_t a) const {
    if(bytes_.empty() || a<0x4000) return 0xff;
    // Linear view only: right-align a <=48 KiB payload inside $4000-$FFFF.
    // Larger/banked cartridges cannot be accurately resolved here.
    if(bytes_.size()>0xc000 && !(bank6Policy_==2&&info_.legacyLinearTrailingEight)) return 0xff;
    const size_t length=bank6Policy_==2&&info_.legacyLinearTrailingEight?bytes_.size()-8u:
                        bank6Policy_==2&&info_.legacyErasedTrailingBank?0x8000u:
                        bank6Policy_==2&&info_.legacyZeroPadded16K?0x4000u:bytes_.size();
    const size_t base=0x10000-length;
    return size_t(a)>=base ? bytes_[size_t(a)-base] : 0xff;
}
}

namespace cipher7800 {
// The v4 mapper/options override the legacy type field when present.
// An unsupported board must never be marked "supported" merely because
// the CPU can fetch a plausible reset vector from its fixed ROM window.
bool Cartridge::pokeyAt4000() const {
    if(bank6Policy_==2&&(info_.legacyPokey450Candidate||info_.legacyPokeyVectorConflict||info_.legacyXmLinearPokeyConflict))return false;
    return info_.hasA78Header && (info_.headerVersion>=4
        ? (info_.audioV4&7u)==5u : (info_.legacyCartType&1u)!=0);
}
const Pokey* Cartridge::pokeyAt(uint16_t address) const {
    if(!info_.hasA78Header)return nullptr;
    if(info_.headerVersion<4){
        if(bank6Policy_==2&&(info_.legacyPokeyVectorConflict||info_.legacyXmLinearPokeyConflict))return nullptr;
        const uint16_t type=(bank6Policy_==2&&info_.legacyPokey450Candidate)?uint16_t((info_.legacyCartType&~1u)|0x40u):info_.legacyCartType;
        // Legacy POKEY@4000 has its 16 registers mirrored across all 16KiB.
        if((type&1u) && address>=0x4000 && address<0x8000)return &pokey_;
        if((type&0x0040u) && address>=0x0450 && address<0x0460)return &pokey_;
        if((type&0x0400u) && address>=0x0440 && address<0x0450)return &pokey_;
        if((type&0x8000u) && address>=0x0800 && address<0x0810)return &pokey_;
        return nullptr;
    }
    const auto audio=info_.audioV4&7u;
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
    if(bank6Policy_==2&&info_.legacyConflictingActivisionRam)return false;
    return (bank6Policy_==2 && info_.legacyActivisionCandidate) || (info_.hasA78Header && (info_.headerVersion>=4 ?
        info_.mapperV4==2 : ((info_.legacyCartType&0x0100u)!=0 && (!(info_.legacyCartType&0x0200u)||bytes_.size()==0x20000u))));
}
bool Cartridge::absolute() const {
    return info_.hasA78Header && (info_.headerVersion>=4 ?
        info_.mapperV4==3 : ((info_.legacyCartType&0x0200u)!=0 && (!(info_.legacyCartType&0x0100u)||bytes_.size()==0x10000u)));
}
bool Cartridge::supergame() const {
    return (bank6Policy_==2 && (info_.legacySupergameRamCandidate||info_.legacyMissingSupergameFlag)) || (info_.hasA78Header && (info_.headerVersion>=4
        ? info_.mapperV4==1 : (info_.legacyCartType&2)!=0));
}
namespace {
uint8_t mappingOption(const CartridgeInfo& inf,unsigned policy){
    if(policy==2 && inf.legacyLinearPokeyConflict)return 0;
    if(policy==2 && (inf.legacyMissingRamFlag||inf.legacyConflictingActivisionRam||inf.legacyMissingLinearRamFlag))return 1;
    if(inf.headerVersion>=4) return uint8_t(inf.mapperOptionsV4&0x7fu);
    if(inf.legacyCartType&0x4000u) return 3; // HALT-selected RAM
    if(inf.legacyCartType&0x20u) return 6; // 32K EXRAM/X2, RAM bank select in D4
    if(inf.legacyCartType&0x80u) return 2; // A8 disconnected
    if(inf.legacyCartType&4u) return 1; // SuperGame 16K RAM at $4000
    if(inf.legacyCartType&8u) return 4; // extra physical 16K ROM at $4000
    if(inf.legacyCartType&16u) return 5; // previous-to-last ROM bank at $4000
    return 0;
}
}
bool Cartridge::souper() const {
    return info_.hasA78Header && (info_.headerVersion>=4 ? info_.mapperV4==4 : (info_.legacyCartType&0x1000u)!=0);
}
unsigned Cartridge::souperRamIndex(uint16_t a) const {
    const unsigned window=(a-0x4000u)>>12;
    const unsigned page=((souperMode_&4u) && window>=2u)?souperPage_[window-2u]:window;
    return page*0x1000u+(a&0xfffu);
}
bool Cartridge::bankset() const {
    return info_.hasA78Header && (info_.headerVersion>=4 ? (info_.mapperOptionsV4&0x80u)!=0 : (info_.legacyCartType&0x2000u)!=0);
}
bool Cartridge::banksetExtended() const {
    return bankset() && !supergame() && bytes_.size()==2u*0xd000u && supportedMapper();
}
bool Cartridge::pokeyWriteOnly4000() const {
    if(bank6Policy_==2&&info_.legacyPokeyWriteOnlyCandidate)return true;
    return bankset() && pokeyAt4000() && ((!supergame() && (bytes_.size()==2u*0xc000u||bytes_.size()==2u*0xd000u)) || (supergame() && mappingOption(info_,bank6Policy_)==5));
}
namespace {
bool powerOfTwo(unsigned n){return n && !(n&(n-1));}
unsigned ramIndex(unsigned offset,unsigned opt,bool dma){
    if(opt==2)return ((offset&0x3e00u)>>1)|(offset&0xffu); // physical A8 disconnected
    return offset+(opt==3 && dma?0x4000u:0u);
}
}
bool Cartridge::supportedMapper() const {
    if(bytes_.empty())return false;
    if(!info_.hasA78Header)return bytes_.size()<=0xc000;
    if(souper()){
        if(!info_.souperExactPayload || bytes_.size()!=0x80000u)return false;
        if(info_.headerVersion>=4)return info_.mapperOptionsV4==0 && info_.audioV4==0 && info_.interruptV4==0;
        return info_.legacyCartType==0x1000u;
    }
    const unsigned opt=mappingOption(info_,bank6Policy_);
    if(bankset()){
        if(activision()||absolute())return false;
        if(info_.headerVersion>=4){
            if(info_.mapperV4>1||((info_.audioV4&~0x1fu)!=0||(info_.audioV4&7u)>5u))return false;
        }else{
            constexpr uint16_t allowed=0xEC53u; // bankset, HALT RAM, SG, bank6, POKEY
            if(info_.legacyCartType&uint16_t(~allowed))return false;
            if((info_.legacyCartType&0x4010u)==0x4010u)return false;
            const unsigned audio=info_.legacyCartType&0x8441u;
            if(audio&&(audio&(audio-1)))return false;
        }
        if(bytes_.size()%2)return false;
        const size_t half=bytes_.size()/2;
        if(opt==3 && pokeyAt4000())return false;
        if(supergame())return half==0x20000u&&(opt==0||opt==3||opt==5);
        return (half==0x8000u&&(opt==0||opt==3)) || ((half==0xc000u||half==0xd000u)&&opt==0);
    }
    if(info_.headerVersion>=4){
        // Non-bankset boards: unsupported mapper/audio options are rejected.
        if(info_.mapperV4>3 || info_.mapperOptionsV4&0x80u ||
           (((info_.audioV4&~0x1fu)!=0||(info_.audioV4&7u)>5u)))return false;
        if(activision() || absolute())
            return opt==0 && bytes_.size()==(activision()?0x20000u:0x10000u);
        if(info_.mapperV4==0){
            return (opt==0 && bytes_.size()<=0xc000) ||
                   ((opt==1||opt==2) && bytes_.size()==0x8000);
        }
        if(opt!=0 && opt!=1 && opt!=2 && opt!=4 && opt!=5 && opt!=6)return false;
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
            const uint16_t boardMask=0x0302u; // geometry resolved the mutually exclusive flags
            const uint16_t type=info_.legacyCartType;
            const uint16_t audio=uint16_t(type&pokeyMask);
            if(type & uint16_t(~(boardMask|pokeyMask|0x0800u)))return false;
            if(audio && (audio&(audio-1u)))return false;
            return bytes_.size()==(activision()?0x20000u:0x10000u);
        }
        const uint16_t type=(bank6Policy_==2&&info_.legacyLinearPokeyConflict)?1u:
            (bank6Policy_==2&&info_.legacyConflictingActivisionRam)?uint16_t((info_.legacyCartType&~0x0100u)|4u):info_.legacyCartType;
        if(type & ~uint16_t(0x00beu|pokeyMask|0x0800u))return false;
        const unsigned pokeyBits=unsigned(type&pokeyMask);
        if(pokeyBits && (pokeyBits & (pokeyBits-1u)))return false;
        if((type & 0x00bcu) && ((type & 0x00bcu) & ((type & 0x00bcu)-1)))return false;
        if(!supergame())return (opt==0 && (bytes_.size()<=0xc000 || (bank6Policy_==2&&info_.legacyLinearTrailingEight))) ||
                               (opt==4 && bytes_.size()==0xc000) ||
                               ((opt==1||opt==2) && bytes_.size()==0x8000);
    }
    if(!supergame())return false;
    // X2 uses data bit 4 for RAM selection on documented 128/256K
    // boards. Do not assume a distinct RAM latch for 512K hardware.
    if(opt==6 && (pokeyAt4000() || (bytes_.size()!=0x20000u && bytes_.size()!=0x40000u)))return false;
    if(opt==4) // SG + 16K dedicated ROM followed by complete switchable banks.
        return bytes_.size()%0x4000u==0 && powerOfTwo(unsigned(bytes_.size()/0x4000u)-1) && bytes_.size()>=3u*0x4000u && bytes_.size()<=33u*0x4000u;
    return bytes_.size()%0x4000u==0 && bytes_.size()>=0x8000 && bytes_.size()<=32u*0x4000u && powerOfTwo(unsigned(bytes_.size()/0x4000u));
}
void Cartridge::resetMapping(){selectedBank_=0;souperMode_=0;souperChr_.fill(0);souperPage_.fill(0);cartRam_.fill(0);pokey_.reset();pokey2_.reset();}
uint8_t Cartridge::read(uint16_t a,bool dma) const {
    if(bytes_.empty()||!supportedMapper()||(a<0x4000&&!(a>=0x3000&&banksetExtended())))return 0xff;
    if(souper()){
        if(a<0x8000)return cartRam_[souperRamIndex(a)];
        if(dma && (souperMode_&1u)){
            if(a>=0xc000)return cartRam_[souperRamIndex(uint16_t(a-0x8000u))];
            if(souperMode_&2u){
                if(a<0xa000)return bytes_[31u*0x4000u+(a-0x8000u)];
                // CHR windows use A7 to choose the register. A12 is not
                // connected in the character window, mirroring Axxx at Bxxx.
                const unsigned reg=souperChr_[(a>>7)&1u];
                const unsigned offset=(reg>>1)*0x1000u+(a&0xf00u)+(reg&1u)*0x80u+(a&0x7fu);
                return bytes_[offset];
            }
        }
        const unsigned bank=a>=0xc000?31u:selectedBank_;
        return bytes_[bank*0x4000u+(a&0x3fffu)];
    }
    const unsigned opt=mappingOption(info_,bank6Policy_);
    if(bankset()){
        const size_t half=bytes_.size()/2, offset=dma?half:0;
        if(a<0x8000 && opt==3)return cartRam_[ramIndex(a-0x4000,opt,dma)];
        if(!supergame()){
            const size_t base=0x10000-half;
            return a>=base?bytes_[offset+a-base]:0xff;
        }
        if(a>=0xc000)return bytes_[offset+half-0x4000+(a-0xc000)];
        if(a>=0x8000)return bytes_[offset+(selectedBank_&7u)*0x4000u+(a-0x8000)];
        if(opt==5)return bytes_[offset+half-0x8000+(a-0x4000)];
        return 0xff;
    }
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
        if((opt==1||opt==2) && a<0x8000)return cartRam_[ramIndex(a-0x4000,opt,false)];
        return readLinear(a);
    }
    const unsigned n=unsigned(bytes_.size()/0x4000);
    const bool extraLast=opt==4 && bank6Policy_==2 && info_.legacyExtraRomLast;
    if(extraLast){
        if(a>=0xc000)return bytes_[(n-2u)*0x4000u+(a-0xc000u)];
        if(a>=0x8000)return bytes_[(unsigned(selectedBank_)%(n-1u))*0x4000u+(a-0x8000u)];
        return bytes_[(n-1u)*0x4000u+(a-0x4000u)];
    }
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
    if(opt==6)return cartRam_[unsigned(selectedBank_&16u)*0x400u+(a-0x4000u)];
    if(opt==1||opt==2)return cartRam_[ramIndex(a-0x4000,opt,false)];
    if(opt==4)return bytes_[a-0x4000];
    if(opt==5)return bytes_[(n-2)*0x4000+(a-0x4000)];
    // Selectable legacy PCB policy: the older headers often omit EXFIX.
    // Header-only mode preserves unmapped behavior, and explicit RAM/ROM/
    // POKEY boards always take precedence. No title/hash detection.
    const bool legacyAuto=bank6Policy_==2 && info_.headerVersion<=2 && (n==4||n==8);
    if(opt==0 && (bank6Policy_==1 || legacyAuto) && !pokeyAt4000() && n>=2)
        return bytes_[(n-2u)*0x4000u+(a-0x4000u)];
    return 0xff;
}
void Cartridge::write(uint16_t a,uint8_t v){
    if(!loaded()||!supportedMapper())return;
    if(souper()){
        if(a>=0x4000&&a<0x8000)cartRam_[souperRamIndex(a)]=v;
        else switch(a){
            case 0x8000:selectedBank_=v&31u;break;
            case 0x8001:souperChr_[0]=v;break;
            case 0x8002:souperChr_[1]=v;break;
            case 0x8003:souperMode_=v&7u;break;
            case 0x8004:souperPage_[0]=v&7u;break;
            case 0x8005:souperPage_[1]=v&7u;break;
            // Reserved and BupChip command addresses do not change memory.
            default:break;
        }
        return;
    }
    const unsigned opt=mappingOption(info_,bank6Policy_);
    if(activision()){if(a>=0xff80u&&a<=0xff87u)selectedBank_=uint8_t(a&7u);return;}
    if(absolute()){if(a>=0x8000u&&a<0xc000u&&(v==1u||v==2u))selectedBank_=uint8_t(v-1u);return;}
    if(supergame() && a>=0x8000 && a<0xc000){selectedBank_=v&31u;return;}
    if(bankset() && opt==3 && a>=0xc000){cartRam_[0x4000+(a-0xc000)]=v;return;}
    if(opt==6 && a>=0x4000 && a<0x8000){cartRam_[unsigned(selectedBank_&16u)*0x400u+(a-0x4000u)]=v;return;}
    if(a>=0x4000 && a<0x8000 && (opt==1||opt==2||opt==3))cartRam_[ramIndex(a-0x4000,opt,false)]=v;
}
}
