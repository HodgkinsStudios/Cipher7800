#pragma once
#include <zlib.h>
#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <deque>
#include <unistd.h>
namespace a7800ui {
namespace fs=std::filesystem;
using Bytes=std::vector<uint8_t>;
inline Bytes read(const fs::path& p,size_t limit=64*1024*1024){
    std::error_code ec; auto n=fs::file_size(p,ec); if(ec||!n||n>limit)return {};
    Bytes b(static_cast<size_t>(n));std::ifstream f(p,std::ios::binary);if(!f.read(reinterpret_cast<char*>(b.data()),b.size()))return {};return b;
}
inline bool atomicWrite(const fs::path& p,const Bytes& b){
    std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;
    std::string tmp=p.string()+".tmp-XXXXXX";int fd=mkstemp(tmp.data());if(fd<0)return false;
    FILE* f=fdopen(fd,"wb");bool ok=false;if(f){bool written=fwrite(b.data(),1,b.size(),f)==b.size();bool flushed=fflush(f)==0;bool closed=fclose(f)==0;ok=written&&flushed&&closed;}else close(fd);
    if(ok){fs::rename(tmp,p,ec);ok=!ec;}if(!ok)fs::remove(tmp,ec);return ok;
}
inline bool atomicText(const fs::path& p,const std::string& t){return atomicWrite(p,Bytes(t.begin(),t.end()));}
inline fs::path dataRoot(){const char* d=getenv("XDG_DATA_HOME");const char* h=getenv("HOME");return (d&&d[0]=='/'?fs::path(d):h&&*h?fs::path(h)/".local/share":fs::path("."))/"HodgkinsStudios/Cipher7800";}
inline std::string hex(unsigned x,int width){std::ostringstream o;o<<std::hex<<std::uppercase<<std::setw(width)<<std::setfill('0')<<x;return o.str();}
inline std::string safe(std::string s){for(char& c:s)if(!std::isalnum(static_cast<unsigned char>(c))&&c!='-'&&c!='_')c='_';if(s.size()>96)s.resize(96);return s.empty()?"7800":s;}
inline std::string identity(const fs::path& p){auto b=read(p);if(b.empty())return {};return safe(p.stem().string())+"-"+hex(::crc32(0,b.data(),b.size()),8);}
}
