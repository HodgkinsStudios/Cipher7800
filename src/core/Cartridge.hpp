#pragma once
#include "Pokey.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace cipher7800 {

struct CartridgeInfo {
    bool hasA78Header = false;
    uint8_t headerVersion = 0;
    uint16_t legacyCartType = 0;
    uint8_t mapperV4 = 0;
    uint8_t mapperOptionsV4 = 0;
    uint16_t audioV4 = 0;
    uint8_t controller1 = 1;
    uint8_t controller2 = 1;
    bool pal = false;
    std::string title;
    std::size_t romBytes = 0;
    std::string warning;
};

class Cartridge {
public:
    bool load(const std::filesystem::path& path, std::string& error);
    bool loadMemory(const uint8_t* data,std::size_t size,const std::string& label,std::string& error);
    void unload();
    bool loaded() const { return !bytes_.empty(); }
    const CartridgeInfo& info() const { return info_; }
    const std::vector<uint8_t>& bytes() const { return bytes_; }
    const std::filesystem::path& path() const { return path_; }
    // ROM-only and narrowly supported standard bank configurations.
    // Unsupported audio/co-processors are rejected, never silently simulated.
    uint8_t readLinear(uint16_t address) const;
    uint8_t read(uint16_t address) const;
    void write(uint16_t address, uint8_t value);
    void resetMapping();
    // Explicit, per-console override for legacy A78 headers that omit the
    // optional SuperGame fixed penultimate bank at $4000-$7FFF. Not a
    // ROM-specific heuristic; it is OFF by default and leaves ROM bytes alone.
    void setForceFixedBank6(bool enabled){forceFixedBank6_=enabled;}
    bool forceFixedBank6()const{return forceFixedBank6_;}
    bool pokeyAt4000() const;
    Pokey* pokeyAt(uint16_t address);
    const Pokey* pokeyAt(uint16_t address) const;
    bool hasSecondPokey() const {return info_.hasA78Header && info_.headerVersion>=4 && info_.audioV4==3u;}
    Pokey& secondPokey(){return pokey2_;}
    Pokey& pokey(){return pokey_;}
    const Pokey& pokey() const{return pokey_;}
    bool supergame() const;
    bool activision() const;
    bool absolute() const;
    bool supportedMapper() const;
    uint8_t selectedBank() const { return selectedBank_; }
private:
    CartridgeInfo info_{};
    std::vector<uint8_t> bytes_;
    std::filesystem::path path_;
    uint8_t selectedBank_ = 0;
    bool forceFixedBank6_ = false;
    Pokey pokey_;
    Pokey pokey2_;
    std::array<uint8_t,0x4000> cartRam_{};
};
}
