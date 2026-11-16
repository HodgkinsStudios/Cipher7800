// CP11 POKEY cartridge map, unconnected input/status, reset, audibility.
// Synthetic ROMs only. Not a POKEY analog/timing accuracy certification.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static std::vector<uint8_t> synthetic(unsigned version,unsigned legacy,unsigned audio){
    std::vector<uint8_t> b(128+32768,0xea);
    std::fill(b.begin(),b.begin()+128,0);b[0]=uint8_t(version);
    const char* magic="ATARI7800";for(int i=0;i<9;++i)b[1+i]=uint8_t(magic[i]);
    b[51]=0x80;b[53]=uint8_t(legacy>>8);b[54]=uint8_t(legacy);
    b[55]=b[56]=1;b[66]=uint8_t(audio);b[67]=uint8_t(audio>>8);
    b[128]=0x4c;b[129]=0x00;b[130]=0x80; // endless JMP 8000
    b[128+0x7ffc]=0;b[128+0x7ffd]=0x80;
    return b;
}
int main(){
    Cipher7800Core* c=cipher7800_create();assert(c);
    auto legacy=synthetic(1,1,0);
    assert(cipher7800_load_rom_bytes(c,legacy.data(),legacy.size(),"pokey-legacy"));
    assert(cipher7800_mapper_supported(c));
    assert(cipher7800_debug_read(c,0x4008)==0xff); // ALLPOT / no attached pots
    assert(cipher7800_debug_read(c,0x400e)==0xff); // no IRQ asserted
    const auto initial=cipher7800_debug_read(c,0x400a);
    cipher7800_debug_write(c,0x4000,17); // AUDF1
    cipher7800_debug_write(c,0x4001,0xAF); // AUDC1 distortion+volume
    cipher7800_debug_write(c,0x4002,5); // AUDF2
    cipher7800_debug_write(c,0x4003,0x2b); // AUDC2
    cipher7800_debug_write(c,0x4008,0x40); // channel 1 fast clock
    cipher7800_debug_write(c,0x4009,0); // STIMER
    cipher7800_step_frame(c);
    assert(cipher7800_frame_count(c)==1);
    assert(cipher7800_debug_read(c,0x400a)!=initial); // RNG evolved
    std::vector<int16_t> pcm(cipher7800_audio_available(c));
    assert(pcm.size()>300 && pcm.size()<2000);
    assert(cipher7800_audio_read_s16(c,pcm.data(),pcm.size())==pcm.size());
    assert(*std::max_element(pcm.begin(),pcm.end()) != *std::min_element(pcm.begin(),pcm.end()));
    cipher7800_audio_mute(c,1);
    cipher7800_step_frame(c);
    std::vector<int16_t> muted(cipher7800_audio_available(c));
    cipher7800_audio_read_s16(c,muted.data(),muted.size());
    assert(std::all_of(muted.begin(),muted.end(),[](int16_t s){return s==0;}));
    cipher7800_reset(c);
    assert(cipher7800_debug_read(c,0x400a)==initial);
    // Legacy header bits for alternate POKEY locations are also decoded.
    for(const uint16_t bits:{uint16_t(0x0040),uint16_t(0x0400),uint16_t(0x8000)}){
        auto bytes=synthetic(2,bits,0);
        assert(cipher7800_load_rom_bytes(c,bytes.data(),bytes.size(),"legacy-pokey-location"));
        assert(cipher7800_mapper_supported(c));
        const uint16_t base=bits==0x40?0x450:bits==0x400?0x440:0x800;
        assert(cipher7800_debug_read(c,uint16_t(base+8))==0xff);
    }
    // Legacy Activision / unknown boards stay explicitly unsupported.
    auto activision=synthetic(2,0x0502,0);
    assert(cipher7800_load_rom_bytes(c,activision.data(),activision.size(),"unsupported-activision"));
    assert(!cipher7800_mapper_supported(c));
    // Newer A78 v4 audio hardware subtype 5 is POKEY at $4000.
    auto v4=synthetic(4,0,5);
    assert(cipher7800_load_rom_bytes(c,v4.data(),v4.size(),"pokey-v4"));
    assert(cipher7800_mapper_supported(c));
    // v4 independently decodes all standard single POKEY placements.
    for(const auto subtype:{1u,2u,4u,5u}){
        v4[66]=uint8_t(subtype);
        assert(cipher7800_load_rom_bytes(c,v4.data(),v4.size(),"pokey-location"));
        assert(cipher7800_mapper_supported(c));
        const uint16_t at=subtype==1?0x440:subtype==2?0x450:subtype==4?0x800:0x4000;
        assert(cipher7800_debug_read(c,uint16_t(at+8))==0xff);
    }
    // Dual v4 POKEY has independent state at $440 and $450.
    v4[66]=3;
    assert(cipher7800_load_rom_bytes(c,v4.data(),v4.size(),"pokey-dual"));
    assert(cipher7800_mapper_supported(c));
    assert(cipher7800_debug_read(c,0x44a)==cipher7800_debug_read(c,0x45a));
    cipher7800_step_frame(c);
    // Explicitly unsupported higher audio bitfields remain unsupported.
    v4[66]=6;
    assert(cipher7800_load_rom_bytes(c,v4.data(),v4.size(),"unsupported-audio"));
    assert(!cipher7800_mapper_supported(c));
    cipher7800_destroy(c);
    std::puts("PASS CP11 POKEY legacy and v4 locations ($440/$450/$800/$4000), dual, RNG, audio, reset/mute");
}
