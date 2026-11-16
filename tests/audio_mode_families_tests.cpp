// CP09: synthetic TIA waveform-family and mute diagnostics, not analog accuracy.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
static std::vector<int16_t> audio(unsigned mode){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(0x8000,0xea);rom[0]=0x4c;rom[1]=0;rom[2]=0x80;
 rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"audio-test"));
 cipher7800_debug_write(c,0x15,mode);cipher7800_debug_write(c,0x17,0);
 cipher7800_debug_write(c,0x19,15);
 cipher7800_step_frame(c);
 std::vector<int16_t> samples(cipher7800_audio_available(c));
 assert(samples.size()>300 && samples.size()<2000);
 assert(cipher7800_audio_read_s16(c,samples.data(),samples.size())==samples.size());
 cipher7800_destroy(c);return samples;
}
int main(){
 auto m8=audio(8),m9=audio(9),pure=audio(4),slow=audio(12);
 assert(m8.size()==m9.size()&&m8.size()==pure.size());
 assert(m8!=m9); // AUDC8=poly9, AUDC9=poly5
 assert(pure!=slow); // AUDC12 has /3 gating; AUDC4 doesn't
 assert(std::any_of(m8.begin(),m8.end(),[](int16_t v){return v>0;}));
 assert(std::any_of(m8.begin(),m8.end(),[](int16_t v){return v<0;}));
 assert(std::any_of(slow.begin(),slow.end(),[](int16_t v){return v>0;}));
 assert(std::any_of(slow.begin(),slow.end(),[](int16_t v){return v<0;}));
 std::puts("PASS CP09 TIA audio: channel polynomial families and divide-by-3 tonal family generate distinct PCM");
}
