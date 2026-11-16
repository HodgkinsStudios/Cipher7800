// CP15: NMOS undocumented but stable LAS ($BB), abs,Y with page-cross.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 // LDY #$01, LDX #$7F, TXS, LAS $81FF,Y; resulting A=X=SP=$55.
 const unsigned code[]={0xa0,0x01,0xa2,0x7f,0x9a,0xbb,0xff,0x81,0xea};
 for(unsigned i=0;i<sizeof(code)/sizeof(*code);i++)rom[i]=uint8_t(code[i]);
 rom[0x0200]=0xd5; // 0xD5 & 0x7F => 0x55
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP15 LAS"));
 assert(cipher7800_step_instruction(c)==2); // LDY
 assert(cipher7800_step_instruction(c)==2); // LDX
 assert(cipher7800_step_instruction(c)==2); // TXS
 assert(cipher7800_step_instruction(c)==5); // page-crossed LAS
 Cipher7800CpuState s{};s.struct_size=sizeof s;
 assert(cipher7800_cpu_state(c,&s));
 assert(s.a==0x55 && s.x==0x55 && s.sp==0x55 && s.pc==0x8008);
 assert(!(s.status&2u) && !(s.status&0x80u));
 cipher7800_destroy(c);
 std::puts("PASS CP15 NMOS LAS abs,Y stack AND load and crossing penalty");
}
