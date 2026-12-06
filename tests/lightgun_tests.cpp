// CP59: XG-1 trigger/sensor pin polarity, raster visibility, and input latch.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
    auto* c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(32768,0xea);
    // Poll active-low sensor without enabling the latch. Count every hit.
    const uint8_t program[]={0x24,0x0c,0x30,0xfc,0xe6,0x40,0x4c,0x00,0x80};
    for(unsigned i=0;i<sizeof program;++i)rom[i]=program[i];
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"synthetic-light-sensor"));
    auto read=[&](unsigned a){return cipher7800_debug_read(c,uint16_t(a));};
    auto write=[&](unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));};
    auto gun=[&](unsigned p,int on,int x,int y,int fire){cipher7800_set_lightgun(c,p,on,x,y,fire);};
    assert(!cipher7800_lightgun_connected(c,0)&&!cipher7800_lightgun_connected(c,1));
    gun(0,1,80,20,0);assert(cipher7800_lightgun_connected(c,0));
    assert((read(0x280)&0xf0)==0xe0 && (read(0x0c)&0x80));
    gun(0,1,80,20,1);assert((read(0x280)&0xf0)==0xf0 && (read(0x0c)&0x80));
    // P2 trigger independently active high on bit 0; joystick keys cannot
    // drive an attached gun's other contacts or synthesize a light pulse.
    gun(1,1,-1,-1,0);assert((read(0x280)&0x0f)==0x0e);
    cipher7800_set_inputs(c,0x0fff);assert(read(0x280)==0xfe);
    assert((read(0x0c)&0x80)&&(read(0x0d)&0x80));
    gun(1,1,-1,-1,1);assert(read(0x280)==0xff);
    // RIOT DDR remains authoritative if software drives the port pin.
    write(0x281,0x10);write(0x280,0);assert(!(read(0x280)&0x10));write(0x281,0);
    // Bright visible pixels cause pulses even if the trigger isn't pressed.
    gun(0,1,80,20,0);write(0x20,0x0f);write(0x3c,0x80);
    cipher7800_step_frame(c);assert(read(0x40)!=0);assert(read(0x0c)&0x80);
    // Dark screen and off-screen aim cannot generate a pulse.
    write(0x40,0);write(0x20,0);cipher7800_step_frame(c);assert(read(0x40)==0);
    gun(0,1,-1,-1,1);write(0x20,0x0f);cipher7800_step_frame(c);assert(read(0x40)==0);
    // The existing TIA latch retains a sensor hit even after the beam passes.
    // Use a second idle fixture so polling cannot wrap the counter.
    rom[0]=0x4c;rom[1]=0;rom[2]=0x80;assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"light-latch"));
    gun(0,1,80,20,0);gun(1,1,-1,-1,0);write(1,0x40);write(0x20,0x0f);write(0x3c,0x80);
    cipher7800_step_frame(c);assert(!(read(0x0c)&0x80));assert(read(0x0d)&0x80);
    write(1,0);assert(read(0x0c)&0x80);assert(read(0x0d)&0x80);
    cipher7800_reset(c);assert(cipher7800_lightgun_connected(c,0)&&cipher7800_lightgun_connected(c,1));
    assert(read(0x280)==0xee&&(read(0x0c)&0x80)&&(read(0x0d)&0x80));
    cipher7800_set_inputs(c,0);gun(0,0,0,0,0);gun(1,0,0,0,0);assert(read(0x280)==0xff);
    cipher7800_set_inputs(c,1u<<4);assert(!(read(0x0c)&0x80));
    cipher7800_destroy(c);puts("PASS CP59: light-gun trigger, independent ports, optical beam pulse, dark/offscreen, latch, reset and joystick restoration");
}
