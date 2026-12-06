// CP15 interrupt-entry observable NMOS bus reads. A PA7 edge IRQ is armed
// before the preceding JMP polls the IRQ line, whose read clears the PA7 latch.
// The CPU must perform discarded PC reads on IRQ entry, not only stack writes.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto*c=cipher7800_create();assert(c);
 std::vector<uint8_t>rom(32768,0xea);
 // CLI; JMP $0285; IRQ vector => $9000.
 rom[0]=0x58;rom[1]=0x4c;rom[2]=0x85;rom[3]=0x02;
 rom[32764]=0;rom[32765]=0x80;
 rom[32766]=0;rom[32767]=0x90;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP15 IRQ bus"));
 assert(cipher7800_step_instruction(c)==2); // CLI
 cipher7800_debug_write(c,0x0281,0x80); // PA7 output DDR
 cipher7800_debug_write(c,0x0286,0); // negative PA7 edge IRQ enabled
 cipher7800_debug_write(c,0x0280,0); // positive -> negative edge
 assert(cipher7800_step_instruction(c)==3); // JMP samples the pending IRQ
 Cipher7800CpuState state{};state.struct_size=sizeof state;
 assert(cipher7800_cpu_state(c,&state));assert(state.pc==0x0285);
 assert(cipher7800_step_instruction(c)==8); // 7 IRQ cycles + 1 slow cycle from two slow half-cycle reads
 assert(cipher7800_cpu_state(c,&state));assert(state.pc==0x9000);
 assert((cipher7800_debug_read(c,0x0285)&0x40)==0); // INSTAT side effect
 cipher7800_destroy(c);
 puts("PASS CP15 NMOS IRQ entry discarded fetches acknowledge mapped PA7 status");
}
