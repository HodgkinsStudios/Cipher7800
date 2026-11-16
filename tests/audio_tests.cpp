#include "cipher7800/core_api.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    assert((cipher7800_api_version()>>16)==1 && (cipher7800_api_version()&0xffffu)>=3);
    auto* c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(0x8000,0xea);
    rom[0]=0x4c;rom[1]=0x00;rom[2]=0x80;
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"audio-test"));
    assert(cipher7800_audio_rate(c)==48000);
    assert(cipher7800_video_nominal_fps(c)==60);
    cipher7800_step_frame(c);
    const size_t first=cipher7800_audio_available(c);
    assert(first>700&&first<900);
    std::array<int16_t,2048> samples{};
    assert(cipher7800_audio_read_s16(c,samples.data(),samples.size())==first);
    assert(std::all_of(samples.begin(),samples.begin()+first,[](int16_t x){return x==0;}));
    assert(cipher7800_audio_available(c)==0);
    // 2-voice TIA registers, first tone with 15 volume, other silent.
    cipher7800_debug_write(c,0x15,4);  // AUDC0 pure tone approximation
    cipher7800_debug_write(c,0x17,3);  // AUDF0
    cipher7800_debug_write(c,0x19,15); // AUDV0
    cipher7800_step_frame(c);
    const size_t n=cipher7800_audio_read_s16(c,samples.data(),samples.size());
    assert(n>700&&n<900);
    const auto minmax=std::minmax_element(samples.begin(),samples.begin()+n);
    assert(*minmax.first<0 && *minmax.second>0);
    // API supports optional audio output and preserves deterministic CPU work.
    cipher7800_audio_mute(c,1);
    cipher7800_step_frame(c);
    const size_t muted=cipher7800_audio_read_s16(c,samples.data(),samples.size());
    assert(std::all_of(samples.begin(),samples.begin()+muted,[](int16_t x){return x==0;}));
    cipher7800_audio_mute(c,0);
    // A frontend that doesn't drain samples cannot allocate unbounded memory.
    for(int i=0;i<55;i++)cipher7800_step_frame(c);
    assert(cipher7800_audio_available(c)<=16384);
    assert(cipher7800_audio_read_s16(c,nullptr,100)==0);
    cipher7800_destroy(c);
    puts("PASS TIA PCM: API v1.3, silent startup, 48 kHz resampling, oscillating tone, mute, bounded audio queue");
}
