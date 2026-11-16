// CP17 NMOS two-cycle NOP performs an observable discarded fetch.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 auto* c=cipher7800_create();assert(c);
 std::vector<uint8_t> rom(32768,0xea);
 // Test executes instructions from ROM, then jumps into the RIOT I/O area.
 // $0283 reads port-B DDR (programmed to $EA = NOP); $0284 reads INTIM.
 // A discarded read of $0284 must acknowledge the underflow flag.
 const uint8_t code[]={
     0xA9,0xEA,        // LDA #$EA
     0x8D,0x83,0x02,  // STA $0283, making DDR opcode EA
     0xA9,0x00,        // LDA #0
     0x8D,0x94,0x02,  // STA $0294 TIM1T=0; underflow on next CPU cycle
     0x4C,0x83,0x02   // JMP $0283
 };
 for(unsigned i=0;i<sizeof(code);++i)rom[i]=code[i];
 rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"CP17-NOP-discard"));
 for(unsigned i=0;i<5;++i)assert(cipher7800_step_instruction(c)>0);
 Cipher7800CpuState state{};state.struct_size=sizeof(state);
 assert(cipher7800_cpu_state(c,&state));assert(state.pc==0x0283);
 // Must have underflow pending, and INSTAT read cannot clear its timer bit.
 assert((cipher7800_debug_read(c,0x285)&0x80u)!=0);
 assert(cipher7800_step_instruction(c)>0); // fetch EA; discard-read INTIM
 assert(cipher7800_cpu_state(c,&state));assert(state.pc==0x0284);
 assert((cipher7800_debug_read(c,0x285)&0x80u)==0);
 cipher7800_destroy(c);
 puts("PASS CP17 SALLY: implied NOP discarded read acknowledges RIOT timer at next PC");
}
