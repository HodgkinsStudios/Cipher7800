// CP09 cartridge mapping regression: synthetic payloads, no commercial ROMs.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
static std::vector<uint8_t> cart(unsigned banks,unsigned type,unsigned mapper,unsigned opt,unsigned version=4){
    std::vector<uint8_t> bytes(128+size_t(banks)*0x4000,0);
    bytes[0]=uint8_t(version);
    const char* magic="ATARI7800";
    for(unsigned j=0;j<9;j++)bytes[1+j]=magic[j];
    const unsigned length=banks*0x4000;
    bytes[49]=uint8_t(length>>24);bytes[50]=uint8_t(length>>16);
    bytes[51]=uint8_t(length>>8);bytes[52]=uint8_t(length);
    bytes[53]=uint8_t(type>>8);bytes[54]=uint8_t(type);
    bytes[55]=bytes[56]=1;
    bytes[64]=uint8_t(mapper);bytes[65]=uint8_t(opt);
    for(unsigned i=0;i<banks;i++)
        std::fill(bytes.begin()+128+i*0x4000,bytes.begin()+128+(i+1)*0x4000,uint8_t(0x70+i));
    // Synthetic NOP sequence / vector to avoid accidental CPU failure.
    bytes[128+(banks-1)*0x4000+0x3ffc]=0;
    bytes[128+(banks-1)*0x4000+0x3ffd]=0xc0;
    return bytes;
}
static void load(Cipher7800Core* c,const std::vector<uint8_t>& b,bool supported){
    assert(cipher7800_load_rom_bytes(c,b.data(),b.size(),"synthetic-mapping"));
    assert(bool(cipher7800_mapper_supported(c))==supported);
}
static uint8_t get(Cipher7800Core* c,unsigned a){return cipher7800_debug_read(c,uint16_t(a));}
static void put(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
int main(){
    auto* c=cipher7800_create();assert(c);
    // v3 48KiB fixed linear ROM $4000-$FFFF, no POKEY.
    load(c,cart(3,8,0,0,3),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x72);
    // v4 32KiB linear + 16KiB cartridge RAM at $4000.
    load(c,cart(2,0,0,1),true);
    assert(get(c,0x4000)==0 && get(c,0x8000)==0x70);
    put(c,0x4000,0x5a);put(c,0x7fff,0xac);
    assert(get(c,0x4000)==0x5a && get(c,0x7fff)==0xac);
    cipher7800_reset(c);assert(get(c,0x4000)==0);
    // v4 SuperGame + RAM: bank switching must not corrupt the RAM.
    load(c,cart(4,2,1,1),true);
    put(c,0x4000,0x32);put(c,0x8000,1);
    assert(get(c,0x4000)==0x32 && get(c,0x8000)==0x71 && get(c,0xc000)==0x73);
    // v4 SuperGame EXFIX: next-to-last bank at $4000, fixed last at $C000.
    load(c,cart(4,2,1,5),true);
    assert(get(c,0x4000)==0x72 && get(c,0xc000)==0x73);
    put(c,0x8000,1);assert(get(c,0x8000)==0x71);
    // v3 SuperGame + ROM at $4000: 144KiB = one extra ROM + eight SG banks.
    load(c,cart(9,2|8,0,0,3),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x78);
    put(c,0x8000,3);assert(get(c,0x8000)==0x74 && get(c,0x4000)==0x70);
    // Physical SuperGame bank select includes the fixed-last bank as a
    // readable bank in the switchable $8000 window, not modulo (N-1).
    load(c,cart(4,2,1,0),true);
    put(c,0x8000,3);assert(get(c,0x8000)==0x73 && get(c,0xc000)==0x73);
    put(c,0x8000,7);assert(get(c,0x8000)==0x73); // 64K board mirrors 2 select lines
    // v4 equivalent, explicit EXROM option.
    load(c,cart(9,2,1,4),true);
    assert(get(c,0x4000)==0x70 && get(c,0x8000)==0x71 && get(c,0xc000)==0x78);
    // Unsupported mapper/audio cannot pretend to be a playable cartridge.
    auto unsupported=cart(4,2,1,0);
    unsupported[67]=1; // CP11: POKEY@440 is implemented
    load(c,unsupported,true);
    unsupported=cart(4,2,1,0);
    unsupported[65]=0x80; // banksets
    load(c,unsupported,false);
    unsupported=cart(4,2,2,0);
    load(c,unsupported,false); // Activision, not implemented
    unsupported=cart(4,2|1,0,0,3);
    load(c,unsupported,true); // CP11: v3 POKEY@4000 register + audio subsystem
    // Legacy RAM-only header with 128K ROM cannot be linear.
    load(c,cart(8,4,0,0,1),true);
    put(c,0x4000,0x42);put(c,0x8000,5);
    assert(get(c,0x4000)==0x42 && get(c,0x8000)==0x75 && get(c,0xc000)==0x77);
    cipher7800_set_bank6_policy(c,0);assert(!cipher7800_mapper_supported(c));
    cipher7800_set_bank6_policy(c,2);assert(cipher7800_mapper_supported(c));
    // A legacy linear descriptor cannot fit a 512K image. Require native
    // footer plus repeated bank-select stores, never just its size.
    auto large=cart(32,0,0,0,1);large[large.size()-7]=0xf7;
    const uint8_t selects[]={0xa9,0,0x8d,0,0x80,0xa9,5,0x8d,0,0x80};
    std::copy(std::begin(selects),std::end(selects),large.end()-0x4000);
    load(c,large,true);put(c,0x8000,31);assert(get(c,0x8000)==get(c,0xc000));
    put(c,0x8000,5);assert(get(c,0x8000)==0x75);
    cipher7800_set_bank6_policy(c,0);assert(!cipher7800_mapper_supported(c));
    cipher7800_set_bank6_policy(c,2);large[0]=4;load(c,large,false);
    large[0]=1;large[large.size()-0x4000+7]=0xea;load(c,large,false);
    // Missing SRAM flag: repeated read/write pairs plus RMW in fixed bank.
    // Use arbitrary addresses (not game names, hashes or fixed signatures).
    auto missing=cart(8,2,0,0,1);
    const uint8_t program[]={0xad,0x23,0x51,0x8d,0x23,0x51,0xad,0x23,0x51,0x8d,0x23,0x51,0xee,0x23,0x51,
                             0xae,0x54,0x62,0x8e,0x54,0x62,0xae,0x54,0x62,0x8e,0x54,0x62};
    std::copy(std::begin(program),std::end(program),missing.end()-0x4000+0x100);
    load(c,missing,true);put(c,0x5123,0x4d);put(c,0x6254,0xb3);put(c,0x8000,3);
    assert(get(c,0x5123)==0x4d && get(c,0x6254)==0xb3 && get(c,0x8000)==0x73);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x5123)==0xff);
    cipher7800_set_bank6_policy(c,1);assert(get(c,0x5123)==0x76);
    cipher7800_set_bank6_policy(c,2);missing[0]=4;missing[64]=1;load(c,missing,true);assert(get(c,0x5123)==0xff);
    missing[0]=1;missing[missing.size()-0x4000+0x100+12]=0xea;load(c,missing,true);assert(get(c,0x5123)==0x76);
    // A modern explicit linear RAM mapper cannot be guessed from size.
    load(c,cart(8,4,0,1,4),false);
    // A legacy banked container with an appended signature footer.
    auto padded=cart(8,6,0,0,2);padded[padded.size()-7]=0xf7;
    const std::vector<uint8_t> footer(padded.end()-128,padded.end());
    padded.insert(padded.end(),footer.begin(),footer.end());
    load(c,padded,true);assert(get(c,0x8000)==0x70 && get(c,0xc000)==0x77);
    padded[padded.size()-128]^=1;load(c,padded,true); // distinct signature, same startup footer
    padded.back()^=1;load(c,padded,false); // differing startup vectors are not a trailer
    padded.back()^=1;padded[0]=4;load(c,padded,false); // explicit modern geometry
    // Conflicting legacy POKEY metadata: indexed writes to both locations
    // permit selecting a separate $0450 chip while keeping the full ROM.
    auto audio=cart(3,1,0,0,1);
    const uint8_t paired[]={0x9d,0x50,0x04,0x9d,0x00,0x40};
    std::copy(std::begin(paired),std::end(paired),audio.begin()+128+0x100);
    load(c,audio,true);assert(get(c,0x4000)==0x70);
    // strict header mode has the original overlapping $4000 POKEY
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)!=0x70);
    cipher7800_set_bank6_policy(c,2);assert(get(c,0x4000)==0x70);
    // POTGO-based alternative audio detection on legacy conflicting ROM
    // geometry. No fixed title/byte signature beyond register operands.
    auto probe=cart(9,0x0b,0,0,1);probe[probe.size()-7]=0xf7;
    const uint8_t potProbe[]={0xa9,0x14,0x8d,0x70,0x04,0xbd,0x50,0x04,0x8d,0x5b,0x04,0xad,0x56,0x04,0xc9,0xe4};
    const auto start=probe.size()-0x4000+0x100;
    std::copy(std::begin(potProbe),std::end(potProbe),probe.begin()+start);
    load(c,probe,true);assert(get(c,0x4000)==0x70);put(c,0x045b,0);assert(get(c,0x0456)==0);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)!=0x70);
    cipher7800_set_bank6_policy(c,2);probe[start+15]=0xe3;load(c,probe,true);assert(get(c,0x4000)!=0x70);
    probe[start+15]=0xe4;probe[52]=1;load(c,probe,true);assert(get(c,0x4000)!=0x70);
    // CP64: conflicting legacy audio and ROM metadata. In auto mode,
    // explicit enable/init and repeated block writes, but no POKEY reads,
    // permit split read/write decode. Strict and modern maps stay unchanged.
    auto split=cart(9,0x0b,0,0,1);split[split.size()-7]=0xf7;
    const auto fixed=split.size()-0x4000u;
    const uint8_t spin[]={0x4c,0,0xc0};
    std::copy(std::begin(spin),std::end(spin),split.begin()+fixed);
    const uint8_t splitInit[]={0xa9,0x10,0x8d,0x70,0x04,0xa9,3,0x8d,0x0f,0x40,0x9d,0,0x40,0x99,0,0x40};
    const auto splitStart=fixed+0x100;
    std::copy(std::begin(splitInit),std::end(splitInit),split.begin()+splitStart);
    load(c,split,true);assert(get(c,0x4000)==0x70&&get(c,0x7fff)==0x70);
    put(c,0x4000,17);put(c,0x4001,0xaf);put(c,0x4008,0x40);put(c,0x4009,0);
    assert(get(c,0x4000)==0x70&&get(c,0x4001)==0x70);
    cipher7800_step_frame(c);std::vector<int16_t> pcm(cipher7800_audio_available(c));
    assert(cipher7800_audio_read_s16(c,pcm.data(),pcm.size())==pcm.size());
    assert(!pcm.empty()&&*std::min_element(pcm.begin(),pcm.end())!=*std::max_element(pcm.begin(),pcm.end()));
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)!=0x70);
    cipher7800_set_bank6_policy(c,2);assert(get(c,0x4000)==0x70);
    auto missingInit=split;missingInit[splitStart+5]=0xea;load(c,missingInit,true);assert(get(c,0x4000)!=0x70);
    auto hasRead=split;hasRead[splitStart+16]=0xbd;hasRead[splitStart+17]=0;hasRead[splitStart+18]=0x40;
    load(c,hasRead,true);assert(get(c,0x4000)!=0x70);
    auto modernSplit=split;modernSplit[0]=4;modernSplit[64]=1;modernSplit[65]=4;modernSplit[67]=5;
    load(c,modernSplit,true);assert(get(c,0x4000)!=0x70);
    // An explicit modern map is not changed by a static inference.
    audio[0]=4;audio[67]=5;load(c,audio,true);assert(get(c,0x4000)!=0x70);
    // Legacy contradictory linear POKEY+RAM+EXROM metadata: exact 32K,
    // native vector, SKCTL/AUDCTL stores and three channel register writes.
    auto conflict=cart(2,0x0d,0,0,1);conflict[conflict.size()-7]=0xf7;
    const uint8_t writes[]={0x8d,0x0f,0x40,0x8d,0x08,0x40,0x8d,0x00,0x40,0x8e,0x01,0x40,0x8c,0x03,0x40};
    std::copy(std::begin(writes),std::end(writes),conflict.begin()+128+0x100);
    load(c,conflict,true);assert(get(c,0x8000)==0x70 && get(c,0xc000)==0x71);
    cipher7800_set_bank6_policy(c,0);assert(!cipher7800_mapper_supported(c));
    cipher7800_set_bank6_policy(c,1);assert(!cipher7800_mapper_supported(c));
    cipher7800_set_bank6_policy(c,2);assert(cipher7800_mapper_supported(c));
    conflict[128+0x100]=0xea;load(c,conflict,false);
    // CP66: omitted 16 KiB linear RAM requires whole-window clear and DLL.
    auto linearRam=cart(2,0,0,0,2);linearRam[linearRam.size()-7]=0x87;
    const size_t clear=128+0x100;
    for(unsigned page=0;page<64;++page){linearRam[clear+page*3]=0x9d;linearRam[clear+page*3+1]=0;linearRam[clear+page*3+2]=uint8_t(0x40+page);}
    const uint8_t dll[]={0xa9,0x80,0x85,0x30,0xa9,0x54,0x85,0x2c};
    std::copy(std::begin(dll),std::end(dll),linearRam.begin()+clear+256);
    load(c,linearRam,true);put(c,0x4000,0x29);put(c,0x7fff,0xb4);
    assert(get(c,0x4000)==0x29&&get(c,0x7fff)==0xb4&&get(c,0x8000)==0x70);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)==0xff);
    cipher7800_set_bank6_policy(c,1);assert(get(c,0x4000)==0xff);
    cipher7800_set_bank6_policy(c,2);put(c,0x4000,0x29);assert(get(c,0x4000)==0x29);
    auto noClear=linearRam;noClear[clear+63*3]=0xea;load(c,noClear,true);assert(get(c,0x4000)==0xff);
    auto noDll=linearRam;noDll[clear+256+5]=0x80;load(c,noDll,true);assert(get(c,0x4000)==0xff);
    auto badLength=linearRam;badLength[52]=1;load(c,badLength,true);assert(get(c,0x4000)==0xff);
    linearRam[0]=4;load(c,linearRam,true);assert(get(c,0x4000)==0xff);
    // CP67: legacy mirrored POKEY flag contradicts every native vector.
    auto vectors=cart(3,1,0,0,1);vectors[vectors.size()-7]=0xf7;
    const uint8_t startup[]={0x78,0xd8,0xa9,7,0x85,1,0x4c,6,0x40};
    std::copy(std::begin(startup),std::end(startup),vectors.begin()+128);
    vectors[128+0x40]=0x40;vectors[128+0x80]=0x40;
    const uint8_t tail[]={0x40,0x40,0,0x40,0x80,0x40};
    std::copy(std::begin(tail),std::end(tail),vectors.end()-6);
    load(c,vectors,true);assert(get(c,0x4000)==0x78&&get(c,0x4040)==0x40);
    cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)!=0x78);
    cipher7800_set_bank6_policy(c,1);assert(get(c,0x4000)!=0x78);
    cipher7800_set_bank6_policy(c,2);assert(get(c,0x4000)==0x78);
    auto changedVector=vectors;changedVector[changedVector.size()-1]=0xc0;
    load(c,changedVector,true);assert(get(c,0x4000)!=0x78);
    auto changedStartup=vectors;changedStartup[128+5]=0x02;
    load(c,changedStartup,true);assert(get(c,0x4000)!=0x78);
    auto modernVectors=vectors;modernVectors[0]=4;modernVectors[67]=5;
    load(c,modernVectors,true);assert(get(c,0x4000)!=0x78);
    auto wrongSize=vectors;wrongSize[52]=1;load(c,wrongSize,true);assert(get(c,0x4000)!=0x78);
    // CP69: do not shift a declared linear image down when a completely
    // erased trailing bank follows its valid native footer. Keep strict
    // physical-file mapping, and reject ambiguous non-erased tails.
    auto erased=cart(2,0,0,0,1);erased[erased.size()-7]=0xe7;
    const uint8_t nativeVectors[]={0x20,0x80,0,0xc0,0x40,0x80};
    std::copy(std::begin(nativeVectors),std::end(nativeVectors),erased.end()-6);
    erased.insert(erased.end(),0x4000,0xff);
    load(c,erased,true);assert(get(c,0x4000)==0xff&&get(c,0x8000)==0x70&&get(c,0xc000)==0x71&&get(c,0xfffd)==0xc0);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x4000)==0x70&&get(c,0xfffd)==0xff);
    cipher7800_set_bank6_policy(c,1);assert(get(c,0x4000)==0x70);
    cipher7800_set_bank6_policy(c,2);assert(get(c,0x4000)==0xff&&get(c,0xfffd)==0xc0);
    auto notErased=erased;notErased.back()=0xfe;load(c,notErased,true);assert(get(c,0x4000)==0x70);
    auto invalidVector=erased;invalidVector[128+0x8000-1]=0x40;load(c,invalidVector,true);assert(get(c,0x4000)==0x70);
    auto wrongFooter=erased;wrongFooter[128+0x8000-7]=0xff;load(c,wrongFooter,true);assert(get(c,0x4000)==0x70);
    auto modernErased=erased;modernErased[0]=4;load(c,modernErased,true);assert(get(c,0x4000)==0x70);
    auto wrongLength=erased;wrongLength[51]=0xc0;load(c,wrongLength,true);assert(get(c,0x4000)==0x70);
    // CP70: a zero-padded 16 KiB native program requires an actual reset
    // prologue as well as a complete zero bank and all valid vectors.
    auto zeros=cart(1,0,0,0,1);zeros[zeros.size()-7]=0xc7;
    const uint8_t shortVectors[]={0x20,0xc0,0,0xc0,0x40,0xc0};
    std::copy(std::begin(shortVectors),std::end(shortVectors),zeros.end()-6);
    const uint8_t nativeInit[]={0x78,0xd8,0xa9,0x17,0x85,1,0x4c,6,0xc0};
    std::copy(std::begin(nativeInit),std::end(nativeInit),zeros.begin()+128);
    zeros.insert(zeros.end(),0x4000,0);zeros[51]=0x80;
    load(c,zeros,true);assert(get(c,0x8000)==0xff&&get(c,0xc000)==0x78&&get(c,0xfffd)==0xc0);
    cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);
    cipher7800_set_bank6_policy(c,0);assert(get(c,0x8000)==0x78&&get(c,0xfffd)==0);
    cipher7800_set_bank6_policy(c,1);assert(get(c,0x8000)==0x78);
    cipher7800_set_bank6_policy(c,2);assert(get(c,0xc000)==0x78);
    auto nonzeroTail=zeros;nonzeroTail.back()=1;load(c,nonzeroTail,true);assert(get(c,0x8000)==0x78);
    auto noNative=zeros;noNative[128+3]=0;load(c,noNative,true);assert(get(c,0x8000)==0x78);
    auto noPrologue=zeros;noPrologue[128+4]=0xea;load(c,noPrologue,true);assert(get(c,0x8000)==0x78);
    auto invalidShort=zeros;invalidShort[128+0x4000-1]=0x80;load(c,invalidShort,true);assert(get(c,0x8000)==0x78);
    auto modernShort=zeros;modernShort[0]=4;load(c,modernShort,true);assert(get(c,0x8000)==0x78);
    auto wrongShortSize=zeros;wrongShortSize[51]=0x40;load(c,wrongShortSize,true);assert(get(c,0x8000)==0x78);
    cipher7800_destroy(c);
    std::puts("PASS CP09 cartridge: linear 48K, linear RAM, SG RAM/EXFIX/EXROM, unsupported boards rejected");
}
