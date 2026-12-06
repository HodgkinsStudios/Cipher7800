#include "cipher7800/core_api.h"
#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <unistd.h>
int main(int argc,char** argv){
    if(argc!=2){std::cerr<<"Usage: bios_file_smoke path/to/user-supplied-bios.rom\n";return 2;}
    const auto temp=std::filesystem::temp_directory_path()/("cipher7800_bios_smoke_"+std::to_string(getpid()));
    setenv("XDG_DATA_HOME",temp.c_str(),1);
    auto* c=cipher7800_create(); if(!c)return 1;
    bool ok=cipher7800_load_bios(c,argv[1])&&cipher7800_bios_available(c);
    if(!ok)std::cerr<<cipher7800_last_error(c)<<'\n';
    cipher7800_destroy(c);
    ok=ok&&std::filesystem::exists(temp/"HodgkinsStudios/Cipher7800/bios/atari7800_bios.rom");
    c=cipher7800_create();
    ok=ok&&c&&cipher7800_load_saved_bios(c)&&cipher7800_bios_available(c);
    if(c)cipher7800_destroy(c);
    std::filesystem::remove_all(temp);
    std::cout<<(ok?"PASS":"FAIL")<<": BIOS imported and reloaded through the public ABI\n";
    return ok?0:1;
}
