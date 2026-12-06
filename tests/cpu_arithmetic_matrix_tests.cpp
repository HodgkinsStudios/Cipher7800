// Independent arithmetic oracle: all binary operand pairs, both carries;
// all *valid* packed BCD pairs using ordinary base-10 arithmetic.
// Decimal NMOS flags follow the Visual6502/6502.org test documentation.
#include "cipher7800/core_api.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
namespace {
unsigned bcd(unsigned n){return 16u*(n/10u)+n%10u;}
int signedByte(unsigned n){return n<128u?int(n):int(n)-256;}
void write(Cipher7800Core*c,unsigned addr,unsigned v){cipher7800_debug_write(c,addr,v);}
void check(Cipher7800Core*c,bool decimal,bool subtract,unsigned lhs,unsigned rhs,unsigned carry){
    const unsigned a=decimal?bcd(lhs):lhs,b=decimal?bcd(rhs):rhs;
    write(c,0x1800,decimal?0xf8:0xd8);
    write(c,0x1801,carry?0x38:0x18);
    write(c,0x1803,a);write(c,0x1804,subtract?0xe9:0x69);write(c,0x1805,b);
    for(int j=0;j<4;++j)assert(cipher7800_step_instruction(c)==2);
    Cipher7800CpuState s{};s.struct_size=sizeof s;assert(cipher7800_cpu_state(c,&s));
    const int binary=subtract?int(a)-int(b)-int(!carry):int(a)+int(b)+int(carry);
    const unsigned result=unsigned(binary)&255u;
    unsigned expected=result;
    bool cflag=subtract?binary>=0:binary>=256;
    const bool zflag=result==0;
    bool nflag=result>=128;
    const int signedResult=subtract?signedByte(a)-signedByte(b)-int(!carry):signedByte(a)+signedByte(b)+int(carry);
    bool vflag=signedResult>127||signedResult< -128;
    if(decimal){
        // Base-10 result and carry independent of emulator's nibble adjust.
        const int d=subtract?int(lhs)-int(rhs)-int(!carry):int(lhs)+int(rhs)+int(carry);
        expected=bcd(unsigned((d+100)%100));
        cflag=subtract?d>=0:d>=100;
        if(!subtract){
            // The NMOS N/V sample at the high-digit adder, before high correction.
            const int highDigit=int(lhs/10)+int(rhs/10)+int(lhs%10+rhs%10+carry>=10);
            nflag=(highDigit%16)>=8;
            const int signedHigh=(lhs/10>=8?int(lhs/10)-16:int(lhs/10))+
                (rhs/10>=8?int(rhs/10)-16:int(rhs/10))+int(lhs%10+rhs%10+carry>=10);
            vflag=signedHigh>7||signedHigh< -8;
        }
    }
    const unsigned flags=unsigned(cflag)|(unsigned(zflag)<<1)|(unsigned(vflag)<<6)|(unsigned(nflag)<<7);
    if(s.a!=expected||(s.status&0xc3u)!=flags){
        std::fprintf(stderr,"arithmetic mismatch D=%d SUB=%d A=%02X B=%02X C=%u actual=%02X/%02X expected=%02X/%02X\n",
            decimal,subtract,a,b,carry,s.a,s.status&0xc3u,expected,flags);
        assert(false);
    }
    assert(cipher7800_step_instruction(c)==3); // JMP $1800
}
}
int main(){
    auto*c=cipher7800_create();assert(c);
    std::vector<uint8_t> rom(32768,0xea);rom[32764]=0;rom[32765]=0x18;
    assert(cipher7800_load_rom_bytes(c,rom.data(),rom.size(),"arithmetic matrix"));
    write(c,0x1802,0xa9);write(c,0x1806,0x4c);write(c,0x1807,0);write(c,0x1808,0x18);
    unsigned count=0;
    for(bool decimal:{false,true})for(bool subtract:{false,true}){
        const unsigned end=decimal?100u:256u;
        for(unsigned a=0;a<end;++a)for(unsigned b=0;b<end;++b)for(unsigned carry=0;carry<2;++carry){
            check(c,decimal,subtract,a,b,carry);++count;
        }
    }
    cipher7800_destroy(c);assert(count==302144u);
    std::printf("PASS CP33 arithmetic matrix: %u cases (262144 binary, 40000 valid BCD ADC/SBC; A/C/N/V/Z)\n",count);
}
