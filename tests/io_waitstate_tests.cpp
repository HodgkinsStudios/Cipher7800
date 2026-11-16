#include "cipher7800/core_api.h"
#include <vector>
#include <cstdio>
#include <cassert>
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 // JMP $8100, then slow I/O read twice, normal RAM read, TIA write twice.
 rom[0]=0x4c;rom[1]=0;rom[2]=0x81;
 const uint8_t prog[]={0xad,0x80,0x02,0xad,0x80,0x02,0xad,0x40,0x00,
   0x8d,0x15,0x00,0x8d,0x16,0x00,0x4c,0x00,0x81};
 for(size_t i=0;i<sizeof prog;i++)rom[0x100+i]=prog[i];
 rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"slow-io"));
 assert(cipher7800_step_instruction(c)==3); // jump
 assert(cipher7800_step_instruction(c)==4); // 4 cycles + 1/2 slow
 assert(cipher7800_step_instruction(c)==5); // carries previous half
 assert(cipher7800_step_instruction(c)==4); // fast RAM read
 assert(cipher7800_step_instruction(c)==4); // TIA store + 1/2
 assert(cipher7800_step_instruction(c)==5); // second TIA store
 cipher7800_destroy(c);
 puts("PASS slow I/O: fractional TIA+RIOT bus access wait states and fast RAM unaffected");
}
