// CP09 public extension tests: detail trace, NULL-header termination, no DMA.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void put(Cipher7800Core* c,unsigned a,unsigned b){cipher7800_debug_write(c,uint16_t(a),uint8_t(b));}
int main(){
 auto*c=cipher7800_create();assert(c);assert(cipher7800_api_version()>=0x00010007u);
 std::vector<uint8_t> r(32768,0xea);r[0]=0x4c;r[1]=0;r[2]=0x80;
 r[0x7ffc]=0;r[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,r.data(),r.size(),"detail-cp09"));
 Cipher7800MariaLineDetail detail{};detail.struct_size=sizeof(detail);
 assert(!cipher7800_maria_line_detail(nullptr,0,&detail));
 assert(!cipher7800_maria_line_detail(c,240,&detail));
 detail.struct_size=4;assert(!cipher7800_maria_line_detail(c,0,&detail));
 detail.struct_size=sizeof(detail);
 put(c,0x2c,0x18);put(c,0x30,0x40);
 put(c,0x1840,0x00);put(c,0x1841,0x18);put(c,0x1842,0x80);
 put(c,0x1843,0x0f);put(c,0x1844,0x18);put(c,0x1845,0x90);
 put(c,0x1880,0x00);put(c,0x1881,0x1f);put(c,0x1882,0x19);put(c,0x1883,0x00);
 put(c,0x1884,0x00);put(c,0x1885,0x00);
 put(c,0x1900,0xc0);put(c,0x23,0x5f);put(c,0x3c,0x40);
 cipher7800_step_frame(c);
 assert(cipher7800_maria_line_detail(c,0,&detail));
 assert(detail.raster==17 && detail.new_zone==1 && detail.dll_entry_address==0x1840);
 assert(detail.display_list_start==0x1880 && detail.display_list_end==0x1886);
 assert(detail.stop_reason==1 && detail.nonzero_graphics_bytes==1);
 assert(detail.zero_graphics_bytes==0 && detail.hole_graphics_bytes==0);
 assert(cipher7800_maria_line_detail(c,1,&detail));
 assert(detail.new_zone==1 && detail.dll_entry_address==0x1843);
 // The NULL header ignores bits 7 and 5. An object immediately after it
 // must not consume DMA clocks or contribute graphics.
 put(c,0x1886,0);put(c,0x1887,0x1f);put(c,0x1888,0x19);put(c,0x1889,8);
 put(c,0x188a,0);put(c,0x188b,0);
 for(unsigned nullFlags:{0u,0x20u,0x80u,0xa0u}){
   put(c,0x1885,nullFlags);cipher7800_step_frame(c);
   assert(cipher7800_maria_line_detail(c,0,&detail));
   assert(detail.display_list_end==0x1886 && detail.stop_reason==1);
   assert(detail.nonzero_graphics_bytes==1);
 }
 put(c,0x3c,0x60);cipher7800_step_frame(c);
 assert(cipher7800_maria_line_detail(c,0,&detail));
 assert(detail.stop_reason==0 && detail.nonzero_graphics_bytes==0);
 cipher7800_destroy(c);
 std::puts("PASS CP09 MARIA trace: DLL cursor, new zone, termination, zero/nonzero graphics and disabled DMA");
}
