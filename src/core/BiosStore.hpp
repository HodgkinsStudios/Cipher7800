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
    bool available() const {return !bytes_.empty();}
    const std::vector<uint8_t>& bytes() const {return bytes_;}
private:
    std::vector<uint8_t> bytes_;
};
}
