#include "cipher7800/core_api.h"
#include "frontend/InputConfig.hpp"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <unistd.h>
namespace fs=std::filesystem;
using namespace cipher7800;
static void writeFile(const fs::path& p,const std::vector<uint8_t>& b){std::ofstream f(p,std::ios::binary);f.write((const char*)b.data(),b.size());assert(f.good());}
int main(){
    const auto tmp=fs::temp_directory_path()/(std::string("cipher7800_cp03_")+std::to_string(getpid()));
    fs::create_directories(tmp);setenv("XDG_DATA_HOME",(tmp/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(tmp/"config").c_str(),1);
    auto* c=cipher7800_create();assert(c);assert(cipher7800_api_version()>>16==1);
    std::vector<uint8_t> bios(4096,0xea);bios[4092]=0x34;bios[4093]=0x12;
    writeFile(tmp/"bios.rom",bios);assert(cipher7800_load_bios(c,(tmp/"bios.rom").c_str()));
    fs::remove(tmp/"bios.rom");assert(cipher7800_bios_available(c));assert(cipher7800_debug_read(c,0xfffc)==0x34);
    auto* c2=cipher7800_create();assert(cipher7800_load_saved_bios(c2));cipher7800_destroy(c2);
    std::vector<uint8_t> rom(32768,0xea);rom[32764]=0x00;rom[32765]=0x80;
    writeFile(tmp/"game.bin",rom);assert(cipher7800_load_rom(c,(tmp/"game.bin").c_str()));
    assert(cipher7800_mapper_supported(c));assert(cipher7800_rom_loaded(c));
    assert(cipher7800_debug_read(c,0xfffc)==0x34);
    cipher7800_debug_write(c,1,4); // INPTCTRL: cartridge mode
    assert(cipher7800_debug_read(c,0xfffc)==0x00);
    cipher7800_debug_write(c,1,1); // lock control; then cannot switch overlay back
    assert(cipher7800_debug_read(c,0xfffc)==0x34);
    cipher7800_debug_write(c,1,5);assert(cipher7800_debug_read(c,0xfffc)==0x34);
    cipher7800_reset(c);
    cipher7800_debug_write(c,1,2); // real BIOS power-on leaves MARIA/RAM disabled
    cipher7800_debug_write(c,0x1800,0x44);assert(cipher7800_debug_read(c,0x1800)==0x44);
    cipher7800_debug_write(c,0x2040,0x7a);assert(cipher7800_debug_read(c,0x0040)==0x7a);
    cipher7800_debug_write(c,0x0140,0x6a);
    assert(cipher7800_debug_read(c,0x2140)==0x6a);
    assert(cipher7800_debug_read(c,0x2040)==0x7a); // distinct RAM chips: not an alias
    cipher7800_debug_write(c,0x2800,0x71);assert(cipher7800_debug_read(c,0x2000)==0x71);
    cipher7800_debug_write(c,0x0480,0x56);assert(cipher7800_debug_read(c,0x0480)==0x56);
    cipher7800_set_inputs(c,1u<<0);assert((cipher7800_debug_read(c,0x0280)&0x10)==0);
    cipher7800_set_inputs(c,0);assert(cipher7800_debug_read(c,0x0280)==0xff);
    cipher7800_debug_write(c,0x0295,2); // /8 timer
    assert(cipher7800_debug_read(c,0x0284)==2);
    cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);
    cipher7800_pause(c,1);cipher7800_step_frame(c);assert(cipher7800_frame_count(c)==1);
    cipher7800_reset(c);assert(cipher7800_frame_count(c)==0);
    // A78 header with SuperGame and 4 banks (bank 3 fixed at C000, bank selection at 8000).
    std::vector<uint8_t> sg(128+4*16384,0);
    sg[0]=4;const std::string magic="ATARI7800";for(size_t i=0;i<magic.size();i++)sg[1+i]=magic[i];
    const std::string title="SupergameFixture";for(size_t i=0;i<title.size();i++)sg[17+i]=title[i];
    sg[50]=1;sg[53]=0;sg[54]=2;sg[55]=1;sg[56]=1;sg[64]=1;
    for(unsigned bank=0;bank<4;bank++)std::fill(sg.begin()+128+bank*16384,sg.begin()+128+(bank+1)*16384,uint8_t(bank+0x10));
    writeFile(tmp/"supergame.a78",sg);
    cipher7800_set_bios_enabled(c,0); // native direct-launch mapper fixture
    assert(cipher7800_load_rom(c,(tmp/"supergame.a78").c_str()));
    assert(cipher7800_mapper_supported(c));
    assert(cipher7800_debug_read(c,0xc000)==0x13);
    assert(cipher7800_debug_read(c,0x8000)==0x10);
    cipher7800_debug_write(c,0x8000,1);assert(cipher7800_debug_read(c,0x8000)==0x11);
    cipher7800_debug_write(c,0x8000,2);assert(cipher7800_debug_read(c,0x8000)==0x12);
    cipher7800_debug_write(c,0x8000,0);assert(cipher7800_debug_read(c,0xc000)==0x13);
    char titleBuf[64];cipher7800_rom_title(c,titleBuf,sizeof(titleBuf));assert(std::string(titleBuf)==title);
    auto oldConfig=tmp/"config/HodgkinsStudios/Cipher7800/input.cfg";fs::create_directories(oldConfig.parent_path());{std::ofstream old(oldConfig);old<<"Cipher7800InputV1\n0 k 4\n";}std::string migrationError;InputConfig migrated;assert(migrated.load(migrationError));assert(migrated.entries[0].key=="k");assert(fs::exists(oldConfig));assert(InputConfig::location()==tmp/"data/HodgkinsStudios/Cipher7800/config/input.cfg");assert(fs::exists(InputConfig::location()));
    InputConfig cfg;cfg.entries[0].key="q";cfg.entries[0].padButton=3;std::string error;
    assert(cfg.save(error));InputConfig loaded;assert(loaded.load(error));assert(loaded.entries[0].key=="q");loaded.resetDefaults();assert(loaded.entries[0].key=="Up");
    assert(!cipher7800_load_bios(c,(tmp/"missing.rom").c_str()));assert(cipher7800_bios_available(c));
    cipher7800_destroy(c);fs::remove_all(tmp);
    std::cout<<"PASS core integration: BIOS, INPTCTRL lock, RAM mirrors, RIOT, inputs, SuperGame, binding persistence\n";
}
