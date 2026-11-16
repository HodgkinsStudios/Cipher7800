#include "BiosStore.hpp"
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <system_error>
#include <chrono>
#include <atomic>
namespace fs=std::filesystem;
namespace cipher7800 {
namespace {
bool readBios(const fs::path& p,std::vector<uint8_t>& bytes,std::string& error) {
    std::error_code ec; const auto size=fs::file_size(p,ec);
    if(ec || (size!=4096 && size!=16384)) {error="Expected a 4 KiB or 16 KiB Atari 7800 BIOS image.";return false;}
    std::ifstream in(p,std::ios::binary);
    if(!in) {error="Unable to open BIOS file.";return false;}
    std::vector<uint8_t> tmp{std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
    if(in.bad()||tmp.size()!=size) {error="Incomplete BIOS read.";return false;}
    bytes=std::move(tmp);error.clear();return true;
}
}
fs::path BiosStore::location() {
    const char* xdg=std::getenv("XDG_DATA_HOME");
    if(xdg && xdg[0]=='/')return fs::path(xdg)/"HodgkinsStudios"/"Cipher7800"/"bios"/"atari7800_bios.rom";
    const char* home=std::getenv("HOME");
    return fs::path(home && *home?home:".")/".local"/"share"/"HodgkinsStudios"/"Cipher7800"/"bios"/"atari7800_bios.rom";
}
bool BiosStore::loadExisting(std::string& error) {
    const auto target=location();
    if(!fs::exists(target)) {bytes_.clear();error="No stored BIOS yet.";return false;}
    std::vector<uint8_t> tmp;
    if(!readBios(target,tmp,error)) {bytes_.clear();return false;}
    bytes_=std::move(tmp);return true;
}
bool BiosStore::import(const fs::path& input,std::string& error) {
    std::vector<uint8_t> tmp;
    if(!readBios(input,tmp,error)) return false;
    const auto dst=location();
    std::error_code ec;
    fs::create_directories(dst.parent_path(),ec);
    if(ec){error="Cannot create persistent BIOS directory: "+ec.message();return false;}
    const auto stage=fs::path(dst.string()+".tmp."+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    {
        std::ofstream out(stage,std::ios::binary|std::ios::trunc);
        if(!out) {error="Cannot write temporary BIOS file.";return false;}
        out.write(reinterpret_cast<const char*>(tmp.data()),static_cast<std::streamsize>(tmp.size()));
        out.close();
        if(!out) {fs::remove(stage,ec);error="BIOS copy failed.";return false;}
    }
    fs::permissions(stage,fs::perms::owner_read|fs::perms::owner_write,fs::perm_options::replace,ec);
    fs::rename(stage,dst,ec);
    if(ec){fs::remove(stage);error="Cannot place BIOS in data directory: "+ec.message();return false;}
    bytes_=std::move(tmp);error.clear();return true;
}
}

namespace cipher7800 {
bool BiosStore::loadMemory(const uint8_t* data,std::size_t size,std::string& error){
    if(!data||(size!=4096&&size!=16384)){error="Invalid BIOS buffer (expected 4/16 KiB)";return false;}
    bytes_.assign(data,data+size);error.clear();return true;
}
}
