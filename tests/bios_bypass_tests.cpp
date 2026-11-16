#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <vector>
#include <iostream>
int main(){
    Cipher7800Core* c=cipher7800_create();assert(c);
    assert(cipher7800_api_version()==0x00010009u);
    assert(cipher7800_bios_enabled(c)==1);
    // Both vectors deliberately distinct. The BIOS is made of safe NOP bytes;
    // the bare 32 KiB linear ROM's vector resides at FFFC/FFFD as well.
    std::vector<uint8_t> rom(32768,0xea);rom[32764]=0x00;rom[32765]=0x90;
    std::vector<uint8_t> bios(4096,0xea);bios[4092]=0x00;bios[4093]=0xf1;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"fixture.bin"));
    assert(cipher7800_load_bios_bytes(c,bios.data(),bios.size()));
    Cipher7800CpuState s{};s.struct_size=sizeof(s);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0xf100);
    assert(cipher7800_debug_read(c,0xfffc)==0x00);
    assert(cipher7800_debug_read(c,0xfffd)==0xf1);
    cipher7800_set_bios_enabled(c,0);
    assert(cipher7800_bios_enabled(c)==0);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x9000);
    assert(cipher7800_debug_read(c,0xfffd)==0x90);
    cipher7800_reset(c);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x9000);
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"reload.bin"));
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0x9000);
    cipher7800_set_bios_enabled(c,1);
    assert(cipher7800_bios_enabled(c)==1);
    assert(cipher7800_cpu_state(c,&s));assert(s.pc==0xf100);
    assert(cipher7800_bios_available(c)==1);
    cipher7800_destroy(c);
    std::cout<<"PASS BIOS on/off preserves ROM/BIOS storage, power-on vectors and reset behavior\n";
}
