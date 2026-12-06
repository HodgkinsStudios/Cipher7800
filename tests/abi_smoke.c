#include "cipher7800/core_api.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
    Cipher7800Core* c=cipher7800_create();assert(c);
    assert((cipher7800_api_version()>>16)==1&&cipher7800_api_version()>=0x00010010u);
    assert(cipher7800_official_opcode_count()==151);
    uint8_t buf[32768]={0};buf[32764]=0;buf[32765]=0x80;
    assert(cipher7800_load_rom_bytes(c,buf,sizeof buf,"Memory ROM"));
    assert(cipher7800_mapper_supported(c));
    assert(!cipher7800_load_bios_bytes(c,buf,3));
    assert(!cipher7800_running(c)==0);
    assert(cipher7800_step_instruction(c)>0);
    cipher7800_pause(c,1);assert(cipher7800_is_paused(c));
    cipher7800_pause(c,0);assert(!cipher7800_is_paused(c));
    Cipher7800CpuState s={0};s.struct_size=sizeof(s);
    assert(cipher7800_cpu_state(c,&s));
    assert(s.sp==0xfa);
    assert(cipher7800_frame_width()==320&&cipher7800_frame_height()==240);
    uint32_t* px=(uint32_t*)malloc(sizeof(uint32_t)*320*240);assert(px);
    assert(cipher7800_copy_frame_argb(c,px,320*240));assert(px[0]==0xff000000u);
    assert(!cipher7800_copy_frame_argb(c,px,320*240-1));
    Cipher7800MariaLineTrace trace={0};trace.struct_size=sizeof trace;
    assert(cipher7800_maria_line_trace(c,0,&trace));
    assert(trace.raster==17);
    assert(!cipher7800_maria_line_trace(c,240,&trace));
    assert(!cipher7800_maria_line_trace(c,0,NULL));
    assert(cipher7800_region_policy(c)==0);
    cipher7800_set_region_policy(c,2);assert(cipher7800_region_policy(c)==2&&cipher7800_video_nominal_fps(c)==50);
    cipher7800_set_region_policy(c,9);assert(cipher7800_region_policy(c)==2);
    cipher7800_set_region_policy(c,0);assert(cipher7800_video_nominal_fps(c)==60);
    assert(cipher7800_expansion_policy(c)==0&&cipher7800_expansion_type(c)==1);
    cipher7800_set_expansion_policy(c,2);assert(cipher7800_expansion_type(c)==2);
    cipher7800_set_expansion_policy(c,4);assert(cipher7800_expansion_policy(c)==2);
    cipher7800_set_expansion_policy(c,3);assert(cipher7800_expansion_type(c)==3);
    cipher7800_set_expansion_policy(c,0);assert(cipher7800_expansion_type(c)==1);
    assert(!cipher7800_paddles_connected(c,0));
    cipher7800_set_paddles(c,0,1,1234,5678,1,0);assert(cipher7800_paddles_connected(c,0));
    cipher7800_set_paddles(c,0,0,0,0,0,0);assert(!cipher7800_paddles_connected(c,0));
    assert(!cipher7800_hsc_available(c));
    uint8_t hsc_rom[4096]={0},nvram[2048]={0};nvram[0]=0x45;
    assert(cipher7800_hsc_import_nvram(c,nvram,sizeof nvram));
    assert(cipher7800_load_hsc_bytes(c,hsc_rom,sizeof hsc_rom));
    assert(cipher7800_hsc_available(c));assert(cipher7800_debug_read(c,0x1000)==0x45);
    cipher7800_unload_hsc(c);assert(!cipher7800_hsc_available(c));
    nvram[0]=0;assert(cipher7800_hsc_export_nvram(c,nvram,sizeof nvram));assert(nvram[0]==0x45);
    free(px);cipher7800_destroy(c);
    puts("PASS pure-C shared-library ABI smoke");
    return 0;
}
