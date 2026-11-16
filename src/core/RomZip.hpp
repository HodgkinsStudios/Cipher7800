#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace cipher7800 {
// Read one unambiguous cartridge image directly into memory. Never unpack a ZIP to disk.
// The caller applies the normal A78/headerless cartridge parser after ZIP CRC validation.
bool readRomFromZip(const std::filesystem::path& archive,
                    std::vector<uint8_t>& bytes,
                    std::string& entryLabel,
                    std::string& error);
}
