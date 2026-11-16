// Self-contained ZIP regression suite. Generates only synthetic test cartridges.
#include "cipher7800/core_api.h"
#include <minizip/zip.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
namespace fs=std::filesystem;
using Bytes=std::vector<uint8_t>;

static Bytes makeRom(const std::string& title){
    Bytes b(128+32768,0xEA);
    b[0]=3;
    const char magic[]="ATARI7800";
    std::copy(magic,magic+9,b.begin()+1);
    std::fill(b.begin()+17,b.begin()+49,0);
    std::copy(title.begin(),title.end(),b.begin()+17);
    b[49]=0;b[50]=0;b[51]=0x80;b[52]=0;
    b[53]=0;b[54]=0; // linear 32 KiB
    b[55]=1;b[56]=1;b[57]=0;
    b[b.size()-4]=0x00;b[b.size()-3]=0x80; // reset vector -> $8000
    return b;
}
static void makeZip(const fs::path& dest,
                    const std::vector<std::pair<std::string,Bytes>>& members,
                    int method=Z_DEFLATED){
    zipFile f=zipOpen64(dest.string().c_str(),APPEND_STATUS_CREATE);
    assert(f);
    for(const auto& e:members){
        zip_fileinfo info{};
        assert(zipOpenNewFileInZip(f,e.first.c_str(),&info,nullptr,0,nullptr,0,nullptr,
                 method,method==Z_DEFLATED?Z_BEST_SPEED:0)==ZIP_OK);
        if(!e.second.empty())assert(zipWriteInFileInZip(f,e.second.data(),unsigned(e.second.size()))==ZIP_OK);
        assert(zipCloseFileInZip(f)==ZIP_OK);
    }
    assert(zipClose(f,nullptr)==ZIP_OK);
}
static std::string currentTitle(Cipher7800Core* c){
    char title[256]{};
    cipher7800_rom_title(c,title,sizeof(title));
    return title;
}
static void reject(Cipher7800Core* c,const fs::path& f,const char* reason){
    const std::string old=currentTitle(c);
    assert(!cipher7800_load_rom(c,f.string().c_str()));
    const std::string error=cipher7800_last_error(c);
    if(error.find(reason)==std::string::npos){std::cerr<<"Expected "<<reason<<"; error: "<<error<<"\n";std::abort();}
    assert(currentTitle(c)==old); // failed ZIP loads must not unload an existing game
}
int main(){
    const fs::path dir=fs::temp_directory_path()/("cipher7800_cp19_zip_test_"+std::to_string(getpid()));
    fs::create_directories(dir);
    struct Cleanup{fs::path path;~Cleanup(){std::error_code ec;fs::remove_all(path,ec);}} cleanup{dir};
    auto* c=cipher7800_create();assert(c);
    const Bytes expected=makeRom("CP19 ZIP ROM TEST");
    const Bytes alternate=makeRom("WRONG BIN ENTRY");
    const fs::path direct=dir/"game.a78";
    {std::ofstream out(direct,std::ios::binary);out.write(reinterpret_cast<const char*>(expected.data()),expected.size());}
    assert(cipher7800_load_rom(c,direct.string().c_str()));
    assert(currentTitle(c)=="CP19 ZIP ROM TEST");
    assert(cipher7800_mapper_supported(c));
    const fs::path stored=dir/"stored.ZIP";
    makeZip(stored,{{"roms/Game.A78",expected}},0);
    assert(cipher7800_load_rom(c,stored.string().c_str()));
    assert(currentTitle(c)=="CP19 ZIP ROM TEST");
    assert(cipher7800_mapper_supported(c));
    const fs::path deflated=dir/"compressed.zip";
    makeZip(deflated,{{"notes/README.txt",Bytes{'n','o','t','e'}},
                      {"backup/wrong.bin",alternate},
                      {"roms/game.a78",expected}});
    assert(cipher7800_load_rom(c,deflated.string().c_str()));
    assert(currentTitle(c)=="CP19 ZIP ROM TEST"); // prefer A78 over BIN
    assert(!fs::exists(dir/"roms")); // no archive extraction to disk
    const fs::path ambiguous=dir/"ambiguous.zip";
    makeZip(ambiguous,{{"first.a78",expected},{"second.a78",alternate}});
    reject(c,ambiguous,"multiple candidate");
    const fs::path none=dir/"no_rom.zip";
    makeZip(none,{{"documentation.txt",Bytes{'x'}}});
    reject(c,none,"no .a78");
    const fs::path corrupt=dir/"corrupt.zip";
    makeZip(corrupt,{{"only.a78",expected}},0);
    {
        std::fstream f(corrupt,std::ios::binary|std::ios::in|std::ios::out);
        f.seekg(0,std::ios::end);const auto size=static_cast<size_t>(f.tellg());
        Bytes archive(size);
        f.seekg(0);f.read(reinterpret_cast<char*>(archive.data()),archive.size());
        // local header: signature + 26 bytes of other data; filename follows.
        assert(archive[0]=='P'&&archive[1]=='K');
        const size_t nameLen=size_t(archive[26]) | (size_t(archive[27])<<8);
        const size_t extraLen=size_t(archive[28]) | (size_t(archive[29])<<8);
        const size_t offset=30+nameLen+extraLen;
        assert(offset<archive.size());
        archive[offset]^=0x20; // mutate stored ROM without updating ZIP CRC
        f.seekp(0);f.write(reinterpret_cast<const char*>(archive.data()),archive.size());
    }
    reject(c,corrupt,"CRC");
    const fs::path oversized=dir/"oversized.zip";
    makeZip(oversized,{{"huge.bin",Bytes(8u*1024u*1024u+129,0xEA)}});
    reject(c,oversized,"safety limit");
    const fs::path invalid=dir/"invalid.zip";
    {std::ofstream out(invalid);out<<"This is not ZIP data";}
    reject(c,invalid,"invalid or corrupt");
    // Direct headerless BIN remains accepted, independently of ZIP handling.
    const fs::path raw=dir/"raw.bin";
    {std::ofstream out(raw,std::ios::binary);out.write(reinterpret_cast<const char*>(expected.data()+128),32768);}
    assert(cipher7800_load_rom(c,raw.string().c_str()));
    assert(cipher7800_mapper_supported(c));
    cipher7800_destroy(c);
    std::cout<<"PASS CP19 core ZIP ROM loading: store/deflate, nested paths, uppercase extension, "
                "A78 preference, CRC, oversized, ambiguous, invalid and raw ROM compatibility\n";
}
