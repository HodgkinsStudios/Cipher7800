#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>

namespace cipher7800 {
// Optional pass-through High Score Cartridge, not an HLE implementation of
// the HSC firmware. The user supplies the original 4 KiB ROM. SRAM is separate
// from console/cart volatile RAM, and survives reset and cartridge changes.
class HighScoreCartridge {
public:
    static constexpr std::size_t RomSize=4096, RamSize=2048;
    bool attach(const uint8_t* data,std::size_t size,std::string& error);
    bool attachFile(const std::filesystem::path& path,std::string& error);
    void detach(){attached_=false;}
    bool attached()const{return attached_;}
    bool mapped(uint16_t a)const{return attached_&&((a>=0x1000u&&a<0x1800u)||(a>=0x3000u&&a<0x4000u));}
    uint8_t read(uint16_t a)const;
    void write(uint16_t a,uint8_t value);
    bool importRam(const uint8_t* data,std::size_t size,std::string& error);
    bool exportRam(uint8_t* out,std::size_t size)const;
    bool loadRamFile(const std::filesystem::path& path,std::string& error);
    bool saveRamFile(const std::filesystem::path& path,std::string& error)const;
private:
    bool attached_=false;
    std::array<uint8_t,RomSize> rom_{};
    std::array<uint8_t,RamSize> ram_{};
};
}
