#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <unistd.h>
namespace fs=std::filesystem;
static std::vector<uint8_t> bios(size_t n,uint16_t pc){std::vector<uint8_t> b(n,0xea);b[n-4]=pc&255;b[n-3]=pc>>8;return b;}
static void write(const fs::path& p,const std::vector<uint8_t>& b){fs::create_directories(p.parent_path());std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());assert(f.good());}
static unsigned pc(Cipher7800Core* c){Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));return s.pc;}
static std::vector<uint8_t> rom(bool pal){std::vector<uint8_t> b(128+32768,0xea);std::fill(b.begin(),b.begin()+128,0);b[0]=1;const char sig[]="ATARI7800";std::copy(sig,sig+9,b.begin()+1);b[51]=0x80;b[55]=1;b[56]=1;b[57]=pal?1:0;b[b.size()-4]=0;b[b.size()-3]=0x90;return b;}
int main(){
 const fs::path tmp=fs::temp_directory_path()/("cipher7800_regional_"+std::to_string(getpid()));fs::remove_all(tmp);
 auto n=bios(4096,0xf100),p=bios(16384,0xc200),n2=bios(4096,0xf300),p2=bios(16384,0xc400),manual=bios(4096,0xf500);
 write(tmp/"inputs/n.rom",n);write(tmp/"inputs/p.rom",p);write(tmp/"inputs/n2.rom",n2);write(tmp/"inputs/p2.rom",p2);write(tmp/"inputs/bad.rom",{1,2});
 for(bool firstPal:{false,true}){
  auto xdg=tmp/(firstPal?"pal_first":"ntsc_first");setenv("XDG_DATA_HOME",xdg.c_str(),1);
  auto* c=cipher7800_create();assert(c);assert(!cipher7800_load_saved_bios(c));
  auto load=[&](const char* name){assert(cipher7800_load_bios(c,(tmp/"inputs"/name).c_str()));};
  auto region=[&](unsigned r,unsigned expected){cipher7800_set_region_policy(c,r);assert(pc(c)==expected);};
  load(firstPal?"p.rom":"n.rom");region(1,firstPal?0xc200:0xf100);region(2,firstPal?0xc200:0xf100);
  load(firstPal?"n.rom":"p.rom");region(1,0xf100);region(2,0xc200);
  auto base=xdg/"HodgkinsStudios/Cipher7800/bios";assert(fs::file_size(base/"atari7800_bios.rom")== (firstPal?16384:4096));assert(fs::file_size(base/(firstPal?"atari7800_ntsc.rom":"atari7800_pal.rom"))==(firstPal?4096:16384));
  load("n2.rom");load("p2.rom");region(1,0xf300);region(2,0xc400);
  assert(!cipher7800_load_bios(c,(tmp/"inputs/bad.rom").c_str()));assert(pc(c)==0xc400);
  auto nr=rom(false),pr=rom(true);cipher7800_set_region_policy(c,0);
  assert(cipher7800_load_rom_bytes(c,nr.data(),nr.size(),"ntsc.a78"));assert(pc(c)==0xf300);
  assert(cipher7800_load_rom_bytes(c,pr.data(),pr.size(),"pal.a78"));assert(pc(c)==0xc400);
  cipher7800_set_bios_enabled(c,0);assert(pc(c)==0x9000);cipher7800_set_bios_enabled(c,1);assert(pc(c)==0xc400);
  assert(cipher7800_load_bios_bytes(c,manual.data(),manual.size()));region(1,0xf500);region(2,0xf500);assert(cipher7800_load_saved_bios(c));assert(pc(c)==0xc400);
  cipher7800_destroy(c);c=cipher7800_create();assert(c);assert(cipher7800_load_saved_bios(c));region(1,0xf300);region(2,0xc400);
  // Corruption of the supplemental slot must not hide the original firmware.
  write(base/(firstPal?"atari7800_ntsc.rom":"atari7800_pal.rom"),{1});assert(cipher7800_load_saved_bios(c));region(1,firstPal?0xc400:0xf300);region(2,firstPal?0xc400:0xf300);
  cipher7800_destroy(c);
 }
 fs::remove_all(tmp);std::cout<<"PASS regional BIOS storage: both import orders, legacy fallback, replacement, cold reload, cartridge/forced timing, bypass, invalid files and explicit memory override\n";
}
