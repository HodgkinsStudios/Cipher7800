#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
int main(){
    auto* c=cipher7800_create();assert(c);
    cipher7800_set_inputs(c,0);
    // The 7800 reads TIA INPT0-5 at $08-$0D, independently of writes
    // to the same bus locations (write-only TIA playfield/reflect regs).
    for(unsigned a=8;a<=13;++a){
        const auto before=cipher7800_debug_read(c,uint16_t(a));
        cipher7800_debug_write(c,uint16_t(a),0xFF);
        assert(cipher7800_debug_read(c,uint16_t(a))==before);
        cipher7800_debug_write(c,uint16_t(a+0x100),0x00);
        assert(cipher7800_debug_read(c,uint16_t(a+0x100))==before);
    }
    // The extra two fire pins are electrically enabled by the RIOT
    // output mode, not automatically just because a button is held.
    cipher7800_set_inputs(c,uint16_t((1u<<4)|(1u<<11)));
    assert((cipher7800_debug_read(c,0x08)&0x80u)==0);
    assert((cipher7800_debug_read(c,0x0b)&0x80u)==0);
    // R6532 RES clears output latches. Merely setting the DDR enables
    // two-button inputs without an explicit SWCHB=0 write.
    cipher7800_debug_write(c,0x283,0x14);
    assert((cipher7800_debug_read(c,0x282)&0x14u)==0);
    assert((cipher7800_debug_read(c,0x08)&0x80u)!=0);
    assert((cipher7800_debug_read(c,0x0b)&0x80u)!=0);
    cipher7800_debug_write(c,0x282,0x00);
    assert((cipher7800_debug_read(c,0x08)&0x80u)!=0);
    assert((cipher7800_debug_read(c,0x0b)&0x80u)!=0);
    assert((cipher7800_debug_read(c,0x0c)&0x80u)==0);
    assert((cipher7800_debug_read(c,0x0d)&0x80u)==0);
    // Switching one port back to single-button mode disables its 2 extra
    // inputs immediately, without a frontend set_inputs() roundtrip.
    cipher7800_debug_write(c,0x282,0x04);
    assert((cipher7800_debug_read(c,0x08)&0x80u)==0);
    assert((cipher7800_debug_read(c,0x0b)&0x80u)!=0);
    cipher7800_debug_write(c,0x282,0x00);
    assert((cipher7800_debug_read(c,0x08)&0x80u)!=0);
    cipher7800_debug_write(c,0x0c,0x80);
    cipher7800_debug_write(c,0x0d,0x80);
    assert((cipher7800_debug_read(c,0x0c)&0x80u)==0);
    assert((cipher7800_debug_read(c,0x0d)&0x80u)==0);
    cipher7800_set_inputs(c,0);
    assert((cipher7800_debug_read(c,0x0c)&0x80u)!=0);
    assert((cipher7800_debug_read(c,0x0d)&0x80u)!=0);
    cipher7800_reset(c);
    assert((cipher7800_debug_read(c,0x0c)&0x80u)!=0);
    assert((cipher7800_debug_read(c,0x0d)&0x80u)!=0);
    cipher7800_destroy(c);
    puts("PASS CP17 TIA: read-only fire/paddle input ports isolated from write-side aliases and mirrors");
}
