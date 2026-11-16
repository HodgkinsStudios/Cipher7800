#include "RomZip.hpp"
#include <minizip/unzip.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <limits>
#include <memory>
#include <type_traits>
#include <zlib.h>
#include <string>

namespace cipher7800 {
namespace {
constexpr std::uint64_t MaxArchiveBytes=128ull*1024*1024;
constexpr std::uint64_t MaxEntryBytes=8ull*1024*1024+128;
constexpr uLong MaxEntries=10000;
constexpr uLong MaxEntryName=4096;

// Returns 2 for A78, 1 for headerless BIN/ROM, 0 for anything else.
int imagePriority(const std::string& name){
    if(name.empty() || name.back()=='/' || name.back()=='\\')return 0;
    auto dot=name.find_last_of('.');
    if(dot==std::string::npos)return 0;
    std::string ext=name.substr(dot);
    std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c){return char(std::tolower(c));});
    return ext==".a78"?2:ext==".bin"||ext==".rom"?1:0;
}
std::string basename(std::string name){
    const auto slash=name.find_last_of("/\\");
    if(slash!=std::string::npos)name.erase(0,slash+1);
    return name;
}
struct ZipCloser {
    void operator()(unzFile file)const{if(file)unzClose(file);}
};
}
bool readRomFromZip(const std::filesystem::path& archive,
                    std::vector<uint8_t>& bytes,
                    std::string& entryLabel,
                    std::string& error){
    bytes.clear();entryLabel.clear();
    std::error_code ec;
    const auto archiveSize=std::filesystem::file_size(archive,ec);
    if(ec || archiveSize==0){error="ZIP file is missing or empty.";return false;}
    if(archiveSize>MaxArchiveBytes){error="ZIP file exceeds the 128 MiB archive safety limit.";return false;}

    // minizip validates the central directory and per-entry CRC; it supports
    // both stored and deflated files, including data-descriptor ZIP archives.
    // ZIP entries are never written to the filesystem.
    using Holder=std::unique_ptr<std::remove_pointer_t<unzFile>,ZipCloser>;
    Holder zip(unzOpen64(archive.c_str()));
    if(!zip){error="Unable to open ZIP archive (invalid or corrupt ZIP).";return false;}
    unz_global_info64 global{};
    if(unzGetGlobalInfo64(zip.get(),&global)!=UNZ_OK){error="Cannot read ZIP central directory.";return false;}
    if(global.number_entry>MaxEntries){error="ZIP contains too many entries (limit 10000).";return false;}

    int bestPriority=0;
    bool ambiguous=false;
    unz64_file_pos chosen{};
    unz_file_info64 chosenInfo{};
    std::string chosenName;
    if(global.number_entry && unzGoToFirstFile(zip.get())!=UNZ_OK){error="Cannot inspect ZIP entries.";return false;}
    for(ZPOS64_T i=0;i<global.number_entry;++i){
        unz_file_info64 info{};
        if(unzGetCurrentFileInfo64(zip.get(),&info,nullptr,0,nullptr,0,nullptr,0)!=UNZ_OK){
            error="Malformed ZIP entry metadata.";return false;
        }
        if(info.size_filename>MaxEntryName){error="ZIP entry name exceeds safety limit.";return false;}
        std::array<char,MaxEntryName+1> name{};
        if(unzGetCurrentFileInfo64(zip.get(),&info,name.data(),static_cast<uLong>(name.size()),nullptr,0,nullptr,0)!=UNZ_OK){
            error="Cannot read ZIP entry name.";return false;
        }
        const std::string filename(name.data(),info.size_filename);
        const int priority=imagePriority(filename);
        if(priority>0){
            if(priority>bestPriority){
                if(unzGetFilePos64(zip.get(),&chosen)!=UNZ_OK){error="Cannot select ZIP ROM entry.";return false;}
                chosenInfo=info;chosenName=filename;bestPriority=priority;ambiguous=false;
            }else if(priority==bestPriority){
                ambiguous=true;
            }
        }
        if(i+1<global.number_entry && unzGoToNextFile(zip.get())!=UNZ_OK){
            error="Truncated ZIP central directory.";return false;
        }
    }
    if(bestPriority==0){error="ZIP contains no .a78, .bin or .rom cartridge image.";return false;}
    if(ambiguous){error="ZIP contains multiple candidate ROMs. Keep one .a78 (or one .bin/.rom) per ZIP.";return false;}
    if(chosenInfo.flag&1u){error="Password-protected ZIP ROMs are not supported.";return false;}
    if(chosenInfo.compression_method!=0 && chosenInfo.compression_method!=Z_DEFLATED){
        error="ZIP ROM must use Store or Deflate compression.";return false;
    }
    if(chosenInfo.uncompressed_size==0 || chosenInfo.uncompressed_size>MaxEntryBytes){
        error="ZIP ROM is empty or exceeds the 8 MiB cartridge safety limit.";return false;
    }
    if(unzGoToFilePos64(zip.get(),&chosen)!=UNZ_OK || unzOpenCurrentFile(zip.get())!=UNZ_OK){
        error="Cannot decompress ZIP ROM entry.";return false;
    }
    // An exact upper bound is enforced both before allocation and while reading.
    std::vector<uint8_t> decoded(static_cast<size_t>(chosenInfo.uncompressed_size));
    size_t position=0;
    while(position<decoded.size()){
        const unsigned chunk=static_cast<unsigned>(std::min<size_t>(decoded.size()-position,65536));
        const int got=unzReadCurrentFile(zip.get(),decoded.data()+position,chunk);
        if(got<=0){unzCloseCurrentFile(zip.get());error="Truncated or corrupt ZIP ROM data.";return false;}
        position+=static_cast<size_t>(got);
    }
    // Read one more byte to reject entries with inconsistent declared sizes.
    uint8_t extra=0;
    const int surplus=unzReadCurrentFile(zip.get(),&extra,1);
    const int closeStatus=unzCloseCurrentFile(zip.get());
    if(surplus!=0 || closeStatus!=UNZ_OK){
        error="ZIP ROM failed decompression or CRC integrity check.";return false;
    }
    entryLabel=basename(chosenName);
    bytes=std::move(decoded);
    error.clear();return true;
}
}
