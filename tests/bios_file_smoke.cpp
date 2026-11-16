#include "core/Emulator.hpp"
#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <unistd.h>
int main(int argc,char** argv){
    if(argc!=2){std::cerr<<"Usage: bios_file_smoke path/to/user-supplied-bios.rom\n";return 2;}
    const auto temp=std::filesystem::temp_directory_path()/("cipher7800_bios_smoke_"+std::to_string(getpid()));
    setenv("XDG_DATA_HOME",temp.c_str(),1);
    cipher7800::Emulator e;std::string error;
    if(!e.loadBios(argv[1],error)){std::cerr<<error<<'\n';return 1;}
    const bool ok=e.biosAvailable()&&std::filesystem::exists(cipher7800::BiosStore::location());
    std::filesystem::remove_all(temp);
    std::cout<<(ok?"PASS":"FAIL")<<": 7800 BIOS loaded from supplied source without bundling\n";
    return ok?0:1;
}
