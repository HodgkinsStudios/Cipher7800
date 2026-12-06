#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>
namespace cipher7800 {
class BiosStore {
public:
    static std::filesystem::path location();
    bool import(const std::filesystem::path& input,std::string& error);
    bool loadMemory(const uint8_t* data,std::size_t size,std::string& error);
    bool loadExisting(std::string& error);
    // Persistent file imports are selected by console region. A memory load
    // remains an explicit single-image override for embedding/debugging.
    void selectRegion(bool pal) {pal_=pal;}
    bool palOnly() const {return !manual_.empty()?manual_.size()==16384:ntsc_.empty()&&!palBytes_.empty();}
    bool available() const {return !bytes().empty();}
    const std::vector<uint8_t>& bytes() const;
private:
    std::vector<uint8_t> ntsc_,palBytes_,manual_;
    bool pal_=false;
};
}
