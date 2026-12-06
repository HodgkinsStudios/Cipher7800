#include "HighScoreCartridge.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <fstream>
#include <system_error>
namespace fs=std::filesystem;
namespace cipher7800 {
namespace {
template<std::size_t N> bool readExact(const fs::path& path,std::array<uint8_t,N>& out,std::string& error,const char* kind){
    std::error_code ec;
    if(fs::file_size(path,ec)!=N || ec){error=std::string(kind)+" must be exactly "+std::to_string(N)+" bytes.";return false;}
    std::ifstream in(path,std::ios::binary);
    if(!in || !in.read(reinterpret_cast<char*>(out.data()),N) || in.peek()!=std::char_traits<char>::eof() || in.bad()){
        error=std::string("Unable to read complete ")+kind+".";return false;
    }
    error.clear();return true;
}
}
bool HighScoreCartridge::attach(const uint8_t* data,std::size_t size,std::string& error){
    if(!data||size!=RomSize){error="HSC ROM must be exactly 4096 bytes.";return false;}
    std::copy_n(data,RomSize,rom_.begin());attached_=true;error.clear();return true;
}
bool HighScoreCartridge::attachFile(const fs::path& path,std::string& error){
    std::array<uint8_t,RomSize> buffer{};
    return readExact(path,buffer,error,"HSC ROM")&&attach(buffer.data(),buffer.size(),error);
}
uint8_t HighScoreCartridge::read(uint16_t a)const{
    if(!mapped(a))return 0xff;
    return a<0x1800u?ram_[a-0x1000u]:rom_[a-0x3000u];
}
void HighScoreCartridge::write(uint16_t a,uint8_t value){
    if(attached_&&a>=0x1000u&&a<0x1800u)ram_[a-0x1000u]=value;
}
bool HighScoreCartridge::importRam(const uint8_t* data,std::size_t size,std::string& error){
    if(!data||size!=RamSize){error="HSC SRAM must be exactly 2048 bytes.";return false;}
    std::copy_n(data,RamSize,ram_.begin());error.clear();return true;
}
bool HighScoreCartridge::exportRam(uint8_t* out,std::size_t size)const{
    if(!out||size!=RamSize)return false;
    std::copy(ram_.begin(),ram_.end(),out);return true;
}
bool HighScoreCartridge::loadRamFile(const fs::path& path,std::string& error){
    std::array<uint8_t,RamSize> buffer{};
    return readExact(path,buffer,error,"HSC SRAM")&&importRam(buffer.data(),buffer.size(),error);
}
bool HighScoreCartridge::saveRamFile(const fs::path& path,std::string& error)const{
    if(path.empty()){error="HSC SRAM output path is empty.";return false;}
    std::error_code ec;
    if(!path.parent_path().empty())fs::create_directories(path.parent_path(),ec);
    if(ec){error="Cannot create HSC SRAM directory: "+ec.message();return false;}
    static std::atomic<unsigned> counter{0};
    const auto stamp=std::chrono::steady_clock::now().time_since_epoch().count();
    auto temp=path;temp+=".tmp."+std::to_string(stamp)+"."+std::to_string(counter++);
    {
        std::ofstream out(temp,std::ios::binary|std::ios::trunc);
        if(!out){error="Cannot create temporary HSC SRAM file.";return false;}
        out.write(reinterpret_cast<const char*>(ram_.data()),ram_.size());out.close();
        if(!out){fs::remove(temp,ec);error="Failed to write HSC SRAM.";return false;}
    }
    fs::permissions(temp,fs::perms::owner_read|fs::perms::owner_write,fs::perm_options::replace,ec);
    if(ec){error="Cannot set HSC SRAM file permissions: "+ec.message();fs::remove(temp,ec);return false;}
    fs::rename(temp,path,ec);
    if(ec){error="Cannot replace HSC SRAM file: "+ec.message();std::error_code ignored;fs::remove(temp,ignored);return false;}
    error.clear();return true;
}
}
