// CP83: indirect character DMA reads two consecutive bytes across pages.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
int main(){
 auto*c=cipher7800_create();assert(c);std::vector<uint8_t> rom(32768,0xea);rom[0]=0x4c;rom[1]=0;rom[2]=0x80;rom[32764]=0;rom[32765]=0x80;
 assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"doublewide synthetic"));
 auto w=[&](unsigned a,unsigned v){cipher7800_debug_write(c,uint16_t(a),uint8_t(v));};
 w(0x2c,0x18);w(0x30,0x40);w(0x1840,1);w(0x1841,0x18);w(0x1842,0x80);for(unsigned z=1;z<=17;++z){w(0x1840+3*z,15);w(0x1841+3*z,0x18);w(0x1842+3*z,0x90);}
 w(0x1880,0x50);w(0x1881,0x60);w(0x1882,0x19);w(0x1883,0x1f);w(0x1884,0);w(0x1885,0);w(0x1886,0);w(0x1890,0);w(0x1891,0);
 w(0x1950,0xff);w(0x34,0x1a);w(0x23,0xaf);w(0x3c,0x50);
 // On both zone rows, only the *second* graphics byte is nonzero.
 // Correct: $1BFF,$1C00 then $1AFF,$1B00. The old core reads
 // $1BFF,$1B00 then $1AFF,$1A00, displaying the wrong second byte.
 w(0x1bff,0);w(0x1aff,0);w(0x1c00,0xc0);w(0x1b00,0x30);w(0x1a00,0);
 cipher7800_step_frame(c);std::vector<uint32_t> pixels(320*240);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
 const auto bg=pixels[319];
 if(pixels[8]==bg||pixels[10]!=bg||pixels[320+8]!=bg||pixels[320+10]==bg){std::fprintf(stderr,"FAIL doublewide page carry: row0=%08x/%08x row1=%08x/%08x bg=%08x\n",pixels[8],pixels[10],pixels[328],pixels[330],bg);return 1;}
 for(unsigned i=0;i<2;++i){Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;assert(cipher7800_maria_line_trace(c,i,&t));assert(t.character_map_reads==1&&t.character_graphics_reads==2&&t.occupied_pixels==2);}
 // Nonboundary case stays unchanged; disabling doublewide removes second byte.
 w(0x1950,0xfe);w(0x1bfe,0);w(0x1bff,0xc0);w(0x1afe,0);w(0x1aff,0x30);
 cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));assert(pixels[8]!=bg&&pixels[330]!=bg);
 w(0x3c,0x40);cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));assert(pixels[8]==bg&&pixels[330]==bg);
 // Exhaust all 256 map indices in both physical line-RAM write modes.
 // The first byte is zero, the second contains exactly one color-3 word.
 // This exercises full 16-bit carry and normal low-byte increment.
 unsigned checks=0;
 w(0x3c,0x50);
 for(unsigned mode:{0u,1u}){
  w(0x1881,mode?0xe0:0x60);
  const unsigned x=mode?4u:8u;
  for(unsigned index=0;index<256;++index){
   w(0x1950,index);
   w(0x1a00+index,0);w(0x1b00+index,0);
   w(0x1a00+index+1,0xc0);w(0x1b00+index+1,0xc0);
   if(index==255)w(0x1a00,0); // wrong-page sentinel
   cipher7800_step_frame(c);assert(cipher7800_copy_frame_argb(c,pixels.data(),pixels.size()));
   for(unsigned row=0;row<2;++row){
    for(unsigned col=0;col<16;++col)if((pixels[row*320+col]!=bg)!=(col==x||col==x+1)){std::fprintf(stderr,"mode=%u index=%u row=%u col=%u pix=%08x bg=%08x expected x=%u\n",mode,index,row,col,pixels[row*320+col],bg,x);return 1;}
    Cipher7800MariaLineTrace t{};t.struct_size=sizeof t;assert(cipher7800_maria_line_trace(c,row,&t));
    assert(t.character_map_reads==1&&t.character_graphics_reads==2&&t.occupied_pixels==2);
    ++checks;
   }
  }
 }
 cipher7800_destroy(c);std::printf("PASS CP83 MARIA: doublewide carry; %u map-index/write-mode/zone-offset pixel checks; single-byte and ordinary controls\n",checks);
}
