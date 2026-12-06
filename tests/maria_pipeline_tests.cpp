#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
static void put(Cipher7800Core* c,unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));}
static std::vector<uint32_t> frame(Cipher7800Core* c){
  std::vector<uint32_t> p(320u*240);
  cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,p.data(),p.size()));return p;
}
int main(){
 auto* c=cipher7800_create();assert(c);
 assert(cipher7800_api_version()>=0x0001000b);
 std::vector<uint8_t> r(32768,0xea);
 r[0]=0x4c;r[1]=0;r[2]=0x80;
 r[0x100]=0x40; // RTI at NMI vector: no external state mutation
 r[0x7ffa]=0;r[0x7ffb]=0x81;r[0x7ffc]=0;r[0x7ffd]=0x80;
 assert(cipher7800_load_rom_bytes(c,r.data(),r.size(),"pipeline-fixture"));
 put(c,0x2c,0x18);put(c,0x30,0x40);
 // Two one-raster zones. The second's DLI belongs at the boundary.
 put(c,0x1840,0);put(c,0x1841,0x18);put(c,0x1842,0x80);
 put(c,0x1843,0x80);put(c,0x1844,0x18);put(c,0x1845,0xa0);
 put(c,0x1846,0);put(c,0x1847,0x18);put(c,0x1848,0xb0);
 // Two overlapping objects on scanline 0. The second has leading transparent pixel.
 put(c,0x1880,0);put(c,0x1881,0x1f);put(c,0x1882,0x19);put(c,0x1883,0);
 put(c,0x1884,1);put(c,0x1885,0x1f);put(c,0x1886,0x19);put(c,0x1887,0);
 put(c,0x1888,0);put(c,0x1889,0);
 put(c,0x1900,0xe4);put(c,0x1901,0x30); // first sprite colors 3,2,1,0 ; overlay transparent then 3
 // Zone 2 first pixel at x=2; zone 3 has no graphics.
 put(c,0x18a0,0);put(c,0x18a1,0x1f);put(c,0x18a2,0x19);put(c,0x18a3,1);
 put(c,0x18a4,0);put(c,0x18a5,0);
 put(c,0x18b0,0);put(c,0x18b1,0);
 put(c,0x21,0x2f);put(c,0x22,0x5f);put(c,0x23,0xaf);
 put(c,0x3c,0x40);
 auto p=frame(c);
 const uint32_t bg=p[319];
 assert(p[0]!=bg && p[2]!=bg);
 assert(p[0]==p[1]); // 160A double-width pixels
 assert(p[2]==p[3]); // overlay color zero did not erase the underlying sprite
 assert(p[4]!=bg); // colored overlay survived
 assert(p[320+0]==bg && p[320+2]!=bg); // next-zone x offset
 assert(p[640]==bg && p[640+2]==bg); // third zone empty
 Cipher7800MariaStats stats{};stats.struct_size=sizeof stats;
 assert(cipher7800_maria_stats(c,&stats));
 assert(stats.zones_loaded>=3);
 assert(stats.dli_signals>=1);
 assert(stats.maria_dma_clocks>stats.zones_loaded*8);
 assert(stats.clipped_graphics_bytes==0);
 // Holey DMA enabled, odd 4KiB data page in $9000 becomes zero,
 // unlike equivalent data in an allowed page.
 put(c,0x1840,0x40);put(c,0x1841,0x18);put(c,0x1842,0x80);
 put(c,0x1880,0);put(c,0x1881,0x1f);put(c,0x1882,0x90);put(c,0x1883,0);
 put(c,0x1884,0);put(c,0x1885,0);
 // Use a ROM at $9000 full of $ea nonzero; holes force all graphics off.
 p=frame(c); assert(p[0]==p[319]);
 put(c,0x1840,0);
 p=frame(c); assert(p[0]!=p[319]);
 // 320D: palette low bits are interleaved into every pixel as low bit.
 put(c,0x1840,0);put(c,0x1880,0);put(c,0x1881,0x7f);
 put(c,0x1882,0x19);put(c,0x1883,0);put(c,0x1884,0);put(c,0x1885,0);
 // With zero G1:G0, physical MARIA RAM is transparent unless Kangaroo
 // is set. Enable Kangaroo to exercise 320D palette-bit selection.
 put(c,0x1900,0);put(c,0x3c,0x46);
 p=frame(c);assert(p[0]==p[1]);assert(p[0]!=p[319]); // palette 3: all color 1
 put(c,0x1881,0x3f); // palette 1: even pixels 0, odd pixels color 1
 p=frame(c);assert(p[0]==p[319]);assert(p[1]!=p[319]);
 // ABI backward compatibility: 320x240 stable and invalid output sizes rejected.
 assert(cipher7800_frame_width()==320&&cipher7800_frame_height()==240);
 assert(!cipher7800_copy_frame_argb(c,p.data(),p.size()-1));
 cipher7800_destroy(c);
 puts("PASS MARIA pipeline: line buffers, overlap transparency, zones/DLI counters, holey DMA, 320D, ABI v1.5");
}
