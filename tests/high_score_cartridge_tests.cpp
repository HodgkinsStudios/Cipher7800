// Standalone HSC memory-map and persistence fixtures. No authentic firmware
// or game ROM is required: all instructions and data below are synthetic.
#include "cipher7800/core_api.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <vector>
namespace fs=std::filesystem;
static uint8_t r(Cipher7800Core*c,unsigned a){return cipher7800_debug_read(c,uint16_t(a));}
static void w(Cipher7800Core*c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
static uint16_t pc(Cipher7800Core*c){Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));return s.pc;}
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> cart(32768,0xea);
    const uint8_t game[]={0x20,0x00,0x30,0x4c,0x03,0x80}; // JSR HSC then loop
    std::copy(std::begin(game),std::end(game),cart.begin());cart[0x7ffc]=0;cart[0x7ffd]=0x80;
    std::array<uint8_t,4096> rom{};
    const uint8_t routine[]={0xa9,0x42,0x8d,0x00,0x10,0xa9,0x63,0x8d,0xff,0x17,0x60};
    std::copy(std::begin(routine),std::end(routine),rom.begin());rom[0x100]=0x55;rom.back()=0x5a;
    assert(cipher7800_load_rom_bytes(c,cart.data(),cart.size(),"synthetic caller"));
    assert(!cipher7800_hsc_available(c));
    w(c,0x2000,0x67);assert(r(c,0x3000)==0x67); // base console shadow unchanged
    assert(!cipher7800_load_hsc_bytes(c,rom.data(),4095));assert(!cipher7800_hsc_available(c));
    assert(r(c,0x3000)==0x67);
    assert(cipher7800_load_hsc_bytes(c,rom.data(),rom.size()));assert(cipher7800_hsc_available(c));
    assert(r(c,0x3000)==0xa9&&r(c,0x3fff)==0x5a&&r(c,0x4000)==0xff);
    w(c,0x3000,0x99);w(c,0x3fff,0x99);assert(r(c,0x3000)==0xa9&&r(c,0x3fff)==0x5a);
    w(c,0x2000,0x23);assert(r(c,0x2000)==0x23&&r(c,0x2800)==0x23&&r(c,0x3000)==0xa9);
    assert(cipher7800_step_instruction(c)==6&&pc(c)==0x3000);
    assert(cipher7800_step_instruction(c)==2);assert(cipher7800_step_instruction(c)==4);
    assert(cipher7800_step_instruction(c)==2);assert(cipher7800_step_instruction(c)==4);
    assert(cipher7800_step_instruction(c)==6&&pc(c)==0x8003);
    assert(r(c,0x1000)==0x42&&r(c,0x17ff)==0x63);
    // HSC RAM is separate from 6116 console RAM and the ROM is read-only.
    w(c,0x1800,0x76);w(c,0x0fff,0x44);assert(r(c,0x1000)==0x42&&r(c,0x17ff)==0x63&&r(c,0x1800)==0x76);
    // Both HSC windows are visible to MARIA, not only CPU/host debug reads.
    w(c,0x1100,0xaa);w(c,0x2c,0x18);w(c,0x30,0x40);
    w(c,0x1840,0);w(c,0x1841,0x18);w(c,0x1842,0x80);
    w(c,0x1843,15);w(c,0x1844,0x18);w(c,0x1845,0xc0);
    w(c,0x1880,0);w(c,0x1881,0x1f);w(c,0x1882,0x31);w(c,0x1883,0);
    w(c,0x1884,0);w(c,0x1885,0x1f);w(c,0x1886,0x11);w(c,0x1887,4);
    w(c,0x1888,0);w(c,0x1889,0);w(c,0x21,0x0f);w(c,0x22,0x08);w(c,0x3c,0x40);
    cipher7800_step_frame(c);std::vector<uint32_t> pixels(320u*240u);
    assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
    assert(pixels[0]==0xffffffffu&&pixels[7]==0xffffffffu);
    assert(pixels[8]==0xff888888u&&pixels[15]==0xff888888u&&pixels[16]==0xff000000u);
    // SRAM battery data survives reset, another game, detach and reattach.
    cipher7800_reset(c);assert(r(c,0x1000)==0x42&&r(c,0x1100)==0xaa&&r(c,0x17ff)==0x63);
    cart[10]=0x33;assert(cipher7800_load_rom_bytes(c,cart.data(),cart.size(),"second cartridge"));assert(r(c,0x1000)==0x42);
    cipher7800_unload_hsc(c);assert(!cipher7800_hsc_available(c));
    w(c,0x2000,0x17);assert(r(c,0x3000)==0x17&&r(c,0x1000)==0xff);
    std::array<uint8_t,2048> expected{},out{};
    assert(cipher7800_hsc_export_nvram(c,expected.data(),expected.size()));assert(expected.front()==0x42&&expected.back()==0x63);
    assert(cipher7800_load_hsc_bytes(c,rom.data(),rom.size()));assert(r(c,0x1000)==0x42);
    assert(!cipher7800_load_hsc_bytes(c,rom.data(),1));assert(cipher7800_hsc_available(c)&&r(c,0x3000)==0xa9);
    assert(!cipher7800_hsc_import_nvram(c,expected.data(),2047));assert(r(c,0x1000)==0x42);
    assert(!cipher7800_hsc_export_nvram(c,out.data(),2047));
    // Explicit raw file export/import across core lifetimes, plus malformed
    // file rejection and failure to replace a directory, without data loss.
    const auto tmp=fs::temp_directory_path()/("cipher7800-hsc-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const auto save=tmp/"nested"/"scores.bin",firmware=tmp/"hsc.bin",bad=tmp/"bad.bin";
    assert(cipher7800_hsc_save_nvram(c,save.c_str()));assert(fs::file_size(save)==2048);
    {std::ofstream f(firmware,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());assert(f);}
    {std::ofstream f(bad,std::ios::binary);f.put('x');}
    assert(!cipher7800_hsc_load_nvram(c,bad.c_str()));assert(r(c,0x1000)==0x42);
    assert(!cipher7800_hsc_save_nvram(c,tmp.c_str()));assert(fs::file_size(save)==2048);
    cipher7800_destroy(c);c=cipher7800_create();assert(c);
    assert(cipher7800_hsc_load_nvram(c,save.c_str()));
    assert(cipher7800_hsc_export_nvram(c,out.data(),out.size())&&out==expected);
    assert(!cipher7800_load_hsc(c,bad.c_str()));assert(!cipher7800_hsc_available(c));
    assert(cipher7800_load_hsc(c,firmware.c_str()));assert(r(c,0x1000)==0x42&&r(c,0x3000)==0xa9);
    assert(cipher7800_load_rom_bytes(c,cart.data(),cart.size(),"synthetic BIOS caller"));
    // BIOS power-on does not expose the native expansion windows. Once
    // real INPTCTRL writes select native mode, HSC is mapped while the
    // BIOS still owns its own window. Authentication path is unchanged.
    std::array<uint8_t,4096> bios{};bios.fill(0xea);bios[0xffc]=0;bios[0xffd]=0xf0;
    const uint8_t boot[]={0xa9,2,0x85,1,0xa9,7,0x85,1};std::copy(std::begin(boot),std::end(boot),bios.begin());
    assert(cipher7800_load_bios_bytes(c,bios.data(),bios.size()));assert(pc(c)==0xf000);
    assert(r(c,0x1000)!=0x42&&r(c,0x3000)!=0xa9);
    assert(cipher7800_step_instruction(c)>0);assert(cipher7800_step_instruction(c)>0);
    assert(r(c,0x1000)==0x42&&r(c,0x3000)==0xa9&&r(c,0xfffd)==0xf0);
    assert(cipher7800_step_instruction(c)>0);assert(cipher7800_step_instruction(c)>0);
    assert(r(c,0xfffd)==0x80&&r(c,0x1000)==0x42);
    cipher7800_set_bios_enabled(c,0);assert(pc(c)==0x8000&&r(c,0x1000)==0x42);
    cipher7800_destroy(c);fs::remove_all(tmp);
    puts("PASS CP74 HSC: CPU execution, ROM protection, MARIA reads, native BIOS gating, battery persistence, exact file validation");
}
