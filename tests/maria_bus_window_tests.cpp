// CP36: bus window boundary must prevent a future CPU write from reaching MARIA.
#include "cipher7800/core_api.h"
#include <cassert>
#include <algorithm>
#include <cstdio>
#include <vector>
static void w(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 // 16 WSYNCs: after the final one, DEX+BNE consume four clocks.
 // STA abs fetches opcode and operands in clocks 5..7. Its write is clock 8,
 // AFTER MARIA's raster-16 object DMA has captured the old graphics byte.
 const uint8_t program[]={0xa2,16,0xa9,0xaa,0x85,0x24,0xca,0xd0,0xfb,0x8d,0,0x28,0x4c,0x0c,0x80};
 for(unsigned i=0;i<sizeof program;++i)rom[i]=program[i];
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"DMA split store"));
 w(c,0x2c,0x18);w(c,0x30,0x40);w(c,0x3c,0x40);
 w(c,0x1840,0x0f);w(c,0x1841,0x18);w(c,0x1842,0x80);
 w(c,0x1880,0);w(c,0x1881,0x1f);w(c,0x1882,0x19);w(c,0x1883,0);
 w(c,0x1884,0);w(c,0x1885,0);w(c,0x2800,0x55);
 w(c,0x21,0x0f);w(c,0x22,0x04);
 cipher7800_step_frame(c);
 std::vector<uint32_t> fb(320u*240u);assert(cipher7800_copy_frame_argb(c,fb.data(),fb.size()));
 assert(cipher7800_debug_read(c,0x2800)==0xaa); // eventual CPU store committed
 assert(fb[0]==0xffffffffu); // MARIA got old color-1 data, not future color-2
 cipher7800_destroy(c);
 // CP71: DMA of RIOT aliases must not arm the timer IRQ or clear PA7.
 c=cipher7800_create();assert(c);
 std::fill(rom.begin(),rom.end(),0xea);
 rom[0]=0x58;rom[1]=0x4c;rom[2]=1;rom[3]=0x80; // CLI; JMP $8001
 rom[0x100]=0xe6;rom[0x101]=0x40;rom[0x102]=0x40; // INC $40; RTI
 rom[32764]=0;rom[32765]=0x80;rom[32766]=0;rom[32767]=0x81;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"DMA RIOT alias isolation"));
 w(c,0x2c,0x18);w(c,0x30,0x40);w(c,0x3c,0x40);
 for(unsigned i=0;i<16;++i){w(c,0x1840+3*i,0);w(c,0x1841+3*i,0x18);w(c,0x1842+3*i,0x80);}
 // Two bytes from $03BE (timer IRQ-enable alias) and $03BF (flags).
 w(c,0x1880,0xbe);w(c,0x1881,0x1e);w(c,0x1882,0x03);w(c,0x1883,0);
 w(c,0x1884,0);w(c,0x1885,0);
 w(c,0x294,0);cipher7800_set_inputs(c,1u<<3); // PA7 falling edge, IRQ disabled
 cipher7800_step_frame(c);
 assert(cipher7800_debug_read(c,0x40)==0);
 assert((cipher7800_debug_read(c,0x285)&0xc0)==0xc0);
 cipher7800_destroy(c);
 puts("PASS CP36: MARIA DMA sees pre-write graphics byte when STA straddles the head boundary");
}
