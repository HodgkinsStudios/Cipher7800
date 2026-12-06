// Cipher7800 NMOS 6502/SALLY instruction interpreter.
// Official opcodes, instruction-level timing, BRK/IRQ/NMI, BCD math.
// Cycle-exact bus phases, HALT and DMA contention remain incomplete.
#include "Hardware.hpp"
#include "MemoryBus.hpp"
#include <array>
#include <cstdint>
namespace cipher7800 {
namespace {
enum class Op : uint8_t { BAD,AHX,SHX,SHY,TAS,ANC,ALR,ARR,AXS,LAS,LAX,SAX,SLO,RLA,SRE,RRA,DCP,ISC,ADC,AND,ASL,BCC,BCS,BEQ,BIT,BMI,BNE,BPL,BRK,BVC,BVS,CLC,CLD,CLI,CLV,CMP,CPX,CPY,DEC,DEX,DEY,EOR,INC,INX,INY,JMP,JSR,LDA,LDX,LDY,LSR,NOP,ORA,PHA,PHP,PLA,PLP,ROL,ROR,RTI,RTS,SBC,SEC,SED,SEI,STA,STX,STY,TAX,TAY,TSX,TXA,TXS,TYA};
enum class Mode : uint8_t { Imp,Acc,Imm,Zp,Zpx,Zpy,Abs,Absx,Absy,Ind,Indx,Indy,Rel };
struct Inst {Op op=Op::BAD;Mode mode=Mode::Imp;uint8_t clocks=0;bool page=false;};
const std::array<Inst,256>& instructions(){
    static const std::array<Inst,256> tbl=[](){std::array<Inst,256> t{};
#define I(hex,op,mode,cycles) t[0x##hex]={Op::op,Mode::mode,cycles,false}
#define P(hex,op,mode,cycles) t[0x##hex]={Op::op,Mode::mode,cycles,true}
I(00,BRK,Imp,7);I(01,ORA,Indx,6);I(05,ORA,Zp,3);I(06,ASL,Zp,5);I(08,PHP,Imp,3);I(09,ORA,Imm,2);I(0A,ASL,Acc,2);I(0D,ORA,Abs,4);I(0E,ASL,Abs,6);
I(10,BPL,Rel,2);P(11,ORA,Indy,5);I(15,ORA,Zpx,4);I(16,ASL,Zpx,6);I(18,CLC,Imp,2);P(19,ORA,Absy,4);P(1D,ORA,Absx,4);I(1E,ASL,Absx,7);
I(20,JSR,Abs,6);I(21,AND,Indx,6);I(24,BIT,Zp,3);I(25,AND,Zp,3);I(26,ROL,Zp,5);I(28,PLP,Imp,4);I(29,AND,Imm,2);I(2A,ROL,Acc,2);I(2C,BIT,Abs,4);I(2D,AND,Abs,4);I(2E,ROL,Abs,6);
I(30,BMI,Rel,2);P(31,AND,Indy,5);I(35,AND,Zpx,4);I(36,ROL,Zpx,6);I(38,SEC,Imp,2);P(39,AND,Absy,4);P(3D,AND,Absx,4);I(3E,ROL,Absx,7);
I(40,RTI,Imp,6);I(41,EOR,Indx,6);I(45,EOR,Zp,3);I(46,LSR,Zp,5);I(48,PHA,Imp,3);I(49,EOR,Imm,2);I(4A,LSR,Acc,2);I(4C,JMP,Abs,3);I(4D,EOR,Abs,4);I(4E,LSR,Abs,6);
I(50,BVC,Rel,2);P(51,EOR,Indy,5);I(55,EOR,Zpx,4);I(56,LSR,Zpx,6);I(58,CLI,Imp,2);P(59,EOR,Absy,4);P(5D,EOR,Absx,4);I(5E,LSR,Absx,7);
I(60,RTS,Imp,6);I(61,ADC,Indx,6);I(65,ADC,Zp,3);I(66,ROR,Zp,5);I(68,PLA,Imp,4);I(69,ADC,Imm,2);I(6A,ROR,Acc,2);I(6C,JMP,Ind,5);I(6D,ADC,Abs,4);I(6E,ROR,Abs,6);
I(70,BVS,Rel,2);P(71,ADC,Indy,5);I(75,ADC,Zpx,4);I(76,ROR,Zpx,6);I(78,SEI,Imp,2);P(79,ADC,Absy,4);P(7D,ADC,Absx,4);I(7E,ROR,Absx,7);
I(81,STA,Indx,6);I(84,STY,Zp,3);I(85,STA,Zp,3);I(86,STX,Zp,3);I(88,DEY,Imp,2);I(8A,TXA,Imp,2);I(8C,STY,Abs,4);I(8D,STA,Abs,4);I(8E,STX,Abs,4);
I(90,BCC,Rel,2);I(91,STA,Indy,6);I(94,STY,Zpx,4);I(95,STA,Zpx,4);I(96,STX,Zpy,4);I(98,TYA,Imp,2);I(99,STA,Absy,5);I(9A,TXS,Imp,2);I(9D,STA,Absx,5);
I(A0,LDY,Imm,2);I(A1,LDA,Indx,6);I(A2,LDX,Imm,2);I(A4,LDY,Zp,3);I(A5,LDA,Zp,3);I(A6,LDX,Zp,3);I(A8,TAY,Imp,2);I(A9,LDA,Imm,2);I(AA,TAX,Imp,2);I(AC,LDY,Abs,4);I(AD,LDA,Abs,4);I(AE,LDX,Abs,4);
I(B0,BCS,Rel,2);P(B1,LDA,Indy,5);I(B4,LDY,Zpx,4);I(B5,LDA,Zpx,4);I(B6,LDX,Zpy,4);I(B8,CLV,Imp,2);P(B9,LDA,Absy,4);I(BA,TSX,Imp,2);P(BC,LDY,Absx,4);P(BD,LDA,Absx,4);P(BE,LDX,Absy,4);
I(C0,CPY,Imm,2);I(C1,CMP,Indx,6);I(C4,CPY,Zp,3);I(C5,CMP,Zp,3);I(C6,DEC,Zp,5);I(C8,INY,Imp,2);I(C9,CMP,Imm,2);I(CA,DEX,Imp,2);I(CC,CPY,Abs,4);I(CD,CMP,Abs,4);I(CE,DEC,Abs,6);
I(D0,BNE,Rel,2);P(D1,CMP,Indy,5);I(D5,CMP,Zpx,4);I(D6,DEC,Zpx,6);I(D8,CLD,Imp,2);P(D9,CMP,Absy,4);P(DD,CMP,Absx,4);I(DE,DEC,Absx,7);
I(E0,CPX,Imm,2);I(E1,SBC,Indx,6);I(E4,CPX,Zp,3);I(E5,SBC,Zp,3);I(E6,INC,Zp,5);I(E8,INX,Imp,2);I(E9,SBC,Imm,2);I(EA,NOP,Imp,2);I(EC,CPX,Abs,4);I(ED,SBC,Abs,4);I(EE,INC,Abs,6);
I(F0,BEQ,Rel,2);P(F1,SBC,Indy,5);I(F5,SBC,Zpx,4);I(F6,INC,Zpx,6);I(F8,SED,Imp,2);P(F9,SBC,Absy,4);P(FD,SBC,Absx,4);I(FE,INC,Absx,7);
// Stable NMOS 6502 unofficial instructions implemented for software that
// intentionally uses their documented silicon behavior. Unstable magic-mask
// instructions remain BAD rather than fabricating a potentially incorrect value.
I(A7,LAX,Zp,3);I(B7,LAX,Zpy,4);I(AF,LAX,Abs,4);P(BF,LAX,Absy,4);I(A3,LAX,Indx,6);P(B3,LAX,Indy,5);
I(87,SAX,Zp,3);I(97,SAX,Zpy,4);I(8F,SAX,Abs,4);I(83,SAX,Indx,6);
I(07,SLO,Zp,5);I(17,SLO,Zpx,6);I(0F,SLO,Abs,6);I(1F,SLO,Absx,7);I(1B,SLO,Absy,7);I(03,SLO,Indx,8);I(13,SLO,Indy,8);
I(27,RLA,Zp,5);I(37,RLA,Zpx,6);I(2F,RLA,Abs,6);I(3F,RLA,Absx,7);I(3B,RLA,Absy,7);I(23,RLA,Indx,8);I(33,RLA,Indy,8);
I(47,SRE,Zp,5);I(57,SRE,Zpx,6);I(4F,SRE,Abs,6);I(5F,SRE,Absx,7);I(5B,SRE,Absy,7);I(43,SRE,Indx,8);I(53,SRE,Indy,8);
I(67,RRA,Zp,5);I(77,RRA,Zpx,6);I(6F,RRA,Abs,6);I(7F,RRA,Absx,7);I(7B,RRA,Absy,7);I(63,RRA,Indx,8);I(73,RRA,Indy,8);
I(C7,DCP,Zp,5);I(D7,DCP,Zpx,6);I(CF,DCP,Abs,6);I(DF,DCP,Absx,7);I(DB,DCP,Absy,7);I(C3,DCP,Indx,8);I(D3,DCP,Indy,8);
I(E7,ISC,Zp,5);I(F7,ISC,Zpx,6);I(EF,ISC,Abs,6);I(FF,ISC,Absx,7);I(FB,ISC,Absy,7);I(E3,ISC,Indx,8);I(F3,ISC,Indy,8);
I(EB,SBC,Imm,2);
// Stable NMOS LAS/TAS stack-load family: LAS $aaaa,Y reads M & S into A,X,S.
// Unlike unstable mask-store opcodes, LAS has deterministic read semantics.
P(BB,LAS,Absy,4);
// Common NMOS masked-store model. Physical chips can vary with RDY/
// analogue timing; XAA and immediate LAX remain deliberately unsupported.
I(93,AHX,Indy,6);I(9F,AHX,Absy,5);I(9E,SHX,Absy,5);I(9C,SHY,Absx,5);I(9B,TAS,Absy,5);
// Deterministic NMOS immediates; exclude magic-mask instructions.
I(0B,ANC,Imm,2);I(2B,ANC,Imm,2);I(4B,ALR,Imm,2);I(6B,ARR,Imm,2);I(CB,AXS,Imm,2);
I(1A,NOP,Imp,2);I(3A,NOP,Imp,2);I(5A,NOP,Imp,2);I(7A,NOP,Imp,2);I(DA,NOP,Imp,2);I(FA,NOP,Imp,2);
I(80,NOP,Imm,2);I(82,NOP,Imm,2);I(89,NOP,Imm,2);I(C2,NOP,Imm,2);I(E2,NOP,Imm,2);
I(04,NOP,Zp,3);I(44,NOP,Zp,3);I(64,NOP,Zp,3);
I(14,NOP,Zpx,4);I(34,NOP,Zpx,4);I(54,NOP,Zpx,4);I(74,NOP,Zpx,4);I(D4,NOP,Zpx,4);I(F4,NOP,Zpx,4);
I(0C,NOP,Abs,4);
P(1C,NOP,Absx,4);P(3C,NOP,Absx,4);P(5C,NOP,Absx,4);P(7C,NOP,Absx,4);P(DC,NOP,Absx,4);P(FC,NOP,Absx,4);
#undef I
#undef P
return t;}();return tbl;
}
constexpr uint8_t C=1,Z=2,Int=4,D=8,B=16,U=32,V=64,N=128;
}
void Cpu6502C::reset(uint16_t vector){pc=vector;a=x=y=0;sp=0xfd;status=U|Int;cycles=7;halted=false;illegalOpcode=0;irqLine=false;nmiPending=false;irqDefer=false;irqPollValid=irqSampled=false;irqSampledSources=0;}
unsigned Cpu6502C::step(MemoryBus& bus){
    if(halted)return 0;
    bus.beginCpuInstruction();
    auto rd=[&](uint16_t addr){return bus.cpuRead(addr);};
    auto wr=[&](uint16_t addr,uint8_t val){bus.cpuWrite(addr,val);};
    auto fetch=[&](){return rd(pc++);};
    auto fetch16=[&](){uint8_t l=fetch(),h=fetch();return uint16_t(l)|(uint16_t(h)<<8);};
    auto push=[&](uint8_t v){wr(uint16_t(0x100|sp),v);--sp;};
    auto pop=[&](){++sp;return rd(uint16_t(0x100|sp));};
    auto flag=[&](uint8_t f){return (status&f)!=0;};
    auto set=[&](uint8_t f,bool v){if(v)status|=f;else status&=uint8_t(~f);};
    auto nz=[&](uint8_t val){set(Z,val==0);set(N,(val&128)!=0);};
    auto interrupt=[&](uint16_t vector,bool brk){
        push(uint8_t(pc>>8));push(uint8_t(pc));
        // NMOS NMI can redirect an IRQ/BRK during its first four cycles.
        // Preserve BRK's original PC and B-bit stack semantics. The bus
        // remembers the choice if DMA suspends either vector byte.
        if(vector==0xfffe && bus.selectNmiVector())vector=0xfffa;
        push(uint8_t((status|U)&uint8_t(~B))|(brk?B:0));status|=Int;
        const uint8_t lo=rd(vector);const uint8_t hi=rd(uint16_t(vector+1));pc=uint16_t(lo)|(uint16_t(hi)<<8);
    };
    if(nmiPending){
        // NMOS interrupt entry performs two discarded opcode reads before
        // pushing state. They are observable when PC targets memory-mapped IO.
        static_cast<void>(rd(pc));static_cast<void>(rd(pc));
        nmiPending=false;irqDefer=false;irqPollValid=true;irqSampled=false;irqSampledSources=0;interrupt(0xfffa,false);
        const unsigned total=7+bus.consumeSlowCycles();cycles+=total;bus.finishCpuInstruction();return total;
    }
    if(irqRequested()){
        irqPollValid=true;irqSampled=false;irqSampledSources=0;
        static_cast<void>(rd(pc));static_cast<void>(rd(pc));
        interrupt(0xfffe,false);
        const unsigned total=7+bus.consumeSlowCycles();cycles+=total;bus.finishCpuInstruction();return total;
    }
    irqDefer=false;
    const bool previousI=flag(Int);
    const uint16_t originalPc=pc;
    const uint8_t opcode=bus.cpuFetchOpcode(pc++);
    const Inst inst=instructions()[opcode];
    if(inst.op==Op::BAD){pc=originalPc;halted=true;illegalOpcode=opcode;bus.finishCpuInstruction();return 0;}
    uint16_t address=0,indexBase=0;bool cross=false;unsigned time=inst.clocks;
    // An NMOS 6502 drives its *unfixed* address onto the bus for indexed
    // stores/RMWs and page-crossing reads. The data may be thrown away, but
    // hardware reads (such as RIOT INSTAT acknowledgement) are observable.
    const bool store=(inst.op==Op::STA||inst.op==Op::STX||inst.op==Op::STY||inst.op==Op::SAX||inst.op==Op::AHX||inst.op==Op::SHX||inst.op==Op::SHY||inst.op==Op::TAS);
    const bool rmw=(inst.op==Op::ASL||inst.op==Op::LSR||inst.op==Op::ROL||inst.op==Op::ROR||
                    inst.op==Op::INC||inst.op==Op::DEC||inst.op==Op::SLO||inst.op==Op::RLA||
                    inst.op==Op::SRE||inst.op==Op::RRA||inst.op==Op::DCP||inst.op==Op::ISC);
    const bool indexedAlwaysDummy=store||rmw;
    const auto intermediate=[](uint16_t base,uint16_t finalAddr){
        return uint16_t((base&0xff00u)|(finalAddr&0xffu));
    };
    auto read16zp=[&](uint8_t zp){const uint8_t lo=rd(zp);const uint8_t hi=rd(uint8_t(zp+1));return uint16_t(lo)|(uint16_t(hi)<<8);};
    switch(inst.mode){
        case Mode::Imm:address=pc++;break;
        case Mode::Zp:address=fetch();break;
        case Mode::Zpx:{const uint8_t base=fetch();static_cast<void>(rd(base));address=uint8_t(base+x);break;}
        case Mode::Zpy:{const uint8_t base=fetch();static_cast<void>(rd(base));address=uint8_t(base+y);break;}
        case Mode::Abs:
            // NMOS JSR fetches only ADL now; the high operand byte is read
            // *after* the stack dummy read and the two return-address writes.
            // Other absolute instructions read both operand bytes normally.
            address=inst.op==Op::JSR?fetch():fetch16();break;
        case Mode::Absx:{uint16_t base=indexBase=fetch16();address=uint16_t(base+x);cross=(base&0xff00)!=(address&0xff00);if(indexedAlwaysDummy||(inst.page&&cross))static_cast<void>(rd(intermediate(base,address)));break;}
        case Mode::Absy:{uint16_t base=indexBase=fetch16();address=uint16_t(base+y);cross=(base&0xff00)!=(address&0xff00);if(indexedAlwaysDummy||(inst.page&&cross))static_cast<void>(rd(intermediate(base,address)));break;}
        case Mode::Ind:{uint16_t ptr=fetch16();const uint8_t lo=rd(ptr);const uint8_t hi=rd(uint16_t((ptr&0xff00)|uint8_t(ptr+1)));address=uint16_t(lo)|(uint16_t(hi)<<8);break;}
        case Mode::Indx:{const uint8_t base=fetch();static_cast<void>(rd(base));address=read16zp(uint8_t(base+x));break;}
        case Mode::Indy:{uint16_t base=indexBase=read16zp(fetch());address=uint16_t(base+y);cross=(base&0xff00)!=(address&0xff00);if(indexedAlwaysDummy||(inst.page&&cross))static_cast<void>(rd(intermediate(base,address)));break;}
        case Mode::Rel:{const int8_t offset=int8_t(fetch());address=uint16_t(pc+offset);break;}
        case Mode::Imp:case Mode::Acc:break;
    }
    if(inst.page&&cross)++time;
    // The second cycle of every two-cycle implied/accumulator instruction
    // is a speculative opcode fetch at the unchanged PC. Perform the bus
    // read rather than accounting only for the cycle: RIOT flags and timer
    // reads are observable if execution takes place in memory-mapped I/O.
    if(inst.clocks==2 && (inst.mode==Mode::Imp||inst.mode==Mode::Acc))
        static_cast<void>(rd(pc));
    auto compare=[&](uint8_t lhs,uint8_t rhs){const unsigned result=unsigned(lhs)-rhs;set(C,lhs>=rhs);nz(uint8_t(result));};
    auto adder=[&](uint8_t rhs,bool subtract){
        const uint8_t oldA=a,operand=subtract?uint8_t(~rhs):rhs;
        const unsigned result=unsigned(a)+operand+(flag(C)?1:0);
        const uint8_t binary=uint8_t(result);
        set(V,((~(oldA^operand))&(oldA^binary)&0x80)!=0);
        if(flag(D)){
            // NMOS ADC N/V sample after low-digit correction, before high correction.
            // Z and the SBC flags sample the binary result.
            nz(binary);
            if(!subtract){
                unsigned low=(oldA&0x0f)+(rhs&0x0f)+(flag(C)?1:0);
                unsigned high=(oldA>>4)+(rhs>>4);
                if(low>9){low+=6;++high;}
                const uint8_t intermediate=uint8_t((high<<4)|(low&15));
                set(N,(intermediate&0x80)!=0);
                set(V,((~(oldA^rhs))&(oldA^intermediate)&0x80)!=0);
                if(high>9)high+=6;
                set(C,high>15);a=uint8_t((high<<4)|(low&15));
            }else{
                int low=int(oldA&15)-int(rhs&15)-(flag(C)?0:1);
                int high=int(oldA>>4)-int(rhs>>4);
                if(low<0){low-=6;--high;}
                if(high<0)high-=6;
                set(C,(result&0x100)!=0);a=uint8_t(high*16+(low&15));
            }
        }else{a=binary;set(C,result>255);nz(a);}
    };
    auto shift=[&](Op op,uint8_t val){uint8_t r=val;const bool carry=flag(C);
        switch(op){case Op::ASL:set(C,(val&128)!=0);r=uint8_t(val<<1);break;
        case Op::LSR:set(C,(val&1)!=0);r=uint8_t(val>>1);break;
        case Op::ROL:set(C,(val&128)!=0);r=uint8_t((val<<1)|(carry?1:0));break;
        case Op::ROR:set(C,(val&1)!=0);r=uint8_t((val>>1)|(carry?128:0));break;
        default:break;}nz(r);return r;};
    bool earlyBranch=false;
    auto branch=[&](bool cond){
        if(!cond)return;
        // Taken NMOS branches perform an instruction-fetch bus read from
        // the original PC, then on a page cross an unfixed-page read. Both
        // are observable bus events, not merely extra cycle counters.
        static_cast<void>(rd(pc));
        ++time;
        if((pc&0xff00u)!=(address&0xff00u)){
            static_cast<void>(rd(uint16_t((pc&0xff00u)|(address&0xffu))));
            ++time;
        }
        earlyBranch=((pc&0xff00u)==(address&0xff00u));
        pc=address;
    };
    switch(inst.op){
        case Op::ADC:adder(rd(address),false);break;case Op::SBC:adder(rd(address),true);break;
        case Op::AND:a&=rd(address);nz(a);break;case Op::ORA:a|=rd(address);nz(a);break;
        case Op::EOR:a^=rd(address);nz(a);break;
        case Op::ASL:case Op::LSR:case Op::ROL:case Op::ROR:
            if(inst.mode==Mode::Acc)a=shift(inst.op,a);else {const uint8_t old=rd(address);wr(address,old);wr(address,shift(inst.op,old));}break;
        case Op::BCC:branch(!flag(C));break;case Op::BCS:branch(flag(C));break;
        case Op::BEQ:branch(flag(Z));break;case Op::BNE:branch(!flag(Z));break;
        case Op::BMI:branch(flag(N));break;case Op::BPL:branch(!flag(N));break;
        case Op::BVC:branch(!flag(V));break;case Op::BVS:branch(flag(V));break;
        case Op::BIT:{uint8_t v=rd(address);set(Z,(a&v)==0);set(N,(v&128)!=0);set(V,(v&64)!=0);break;}
        case Op::BRK:static_cast<void>(fetch());interrupt(0xfffe,true);break;
        case Op::CLC:set(C,false);break;case Op::CLD:set(D,false);break;
        case Op::CLI:set(Int,false);break;case Op::CLV:set(V,false);break;
        case Op::SEC:set(C,true);break;case Op::SED:set(D,true);break;case Op::SEI:set(Int,true);break;
        case Op::CMP:compare(a,rd(address));break;case Op::CPX:compare(x,rd(address));break;case Op::CPY:compare(y,rd(address));break;
        case Op::DEC:{uint8_t old=rd(address);wr(address,old);uint8_t v=uint8_t(old-1);wr(address,v);nz(v);break;}
        case Op::INC:{uint8_t old=rd(address);wr(address,old);uint8_t v=uint8_t(old+1);wr(address,v);nz(v);break;}
        case Op::DEX:--x;nz(x);break;case Op::DEY:--y;nz(y);break;
        case Op::INX:++x;nz(x);break;case Op::INY:++y;nz(y);break;
        case Op::JMP:pc=address;break;
        case Op::JSR:{
            // T2: stack-address dummy read, T3/T4: return PC writes, T5:
            // read the target high byte. `pc` still points at the high byte,
            // which is exactly the address RTS must later increment.
            static_cast<void>(rd(uint16_t(0x100u|sp)));
            const uint16_t ret=pc;
            push(uint8_t(ret>>8));push(uint8_t(ret));
            pc=uint16_t(address|(uint16_t(fetch())<<8));break;
        }
        case Op::RTS:{
            static_cast<void>(rd(pc));
            static_cast<void>(rd(uint16_t(0x100u|sp)));
            const uint8_t l=pop(),h=pop();
            const uint16_t ret=uint16_t((uint16_t(h)<<8)|l);
            static_cast<void>(rd(ret)); // cycle 6: discarded pre-increment fetch
            pc=uint16_t(ret+1u);break;
        }
        case Op::RTI:{
            static_cast<void>(rd(pc));
            static_cast<void>(rd(uint16_t(0x100u|sp)));
            status=(pop()|U)&uint8_t(~B);
            const uint8_t l=pop(),h=pop();pc=uint16_t(l)|(uint16_t(h)<<8);break;
        }
        case Op::LDA:a=rd(address);nz(a);break;case Op::LDX:x=rd(address);nz(x);break;case Op::LDY:y=rd(address);nz(y);break;
        case Op::STA:wr(address,a);break;case Op::STX:wr(address,x);break;case Op::STY:wr(address,y);break;
        case Op::PHA:static_cast<void>(rd(pc));push(a);break;
        case Op::PHP:static_cast<void>(rd(pc));push(status|B|U);break;
        case Op::PLA:
            static_cast<void>(rd(pc));
            static_cast<void>(rd(uint16_t(0x100u|sp)));
            a=pop();nz(a);break;
        case Op::PLP:
            static_cast<void>(rd(pc));
            static_cast<void>(rd(uint16_t(0x100u|sp)));
            status=(pop()|U)&uint8_t(~B);break;
        case Op::NOP:
            // Implied NOP has already performed its second-cycle bus read;
            // operand NOPs perform one final access at the effective address.
            if(inst.mode!=Mode::Imp)static_cast<void>(rd(address));
            break;
        case Op::ANC:a&=rd(address);nz(a);set(C,(a&0x80u)!=0);break;
        case Op::ALR:a&=rd(address);set(C,(a&1u)!=0);a=uint8_t(a>>1);nz(a);break;
        case Op::ARR:{
            // NMOS AND+ROR/ADC hybrid. Decimal adjustment changes A and C
            // after the rotate; N/Z/V retain the pre-adjustment values.
            const uint8_t masked=uint8_t(a&rd(address));
            a=uint8_t((masked>>1)|(flag(C)?0x80u:0u));
            nz(a);set(V,((masked^a)&0x40u)!=0);
            if(flag(D)){
                const unsigned lo=masked&15u,hi=masked>>4;
                if(lo+(lo&1u)>5u)a=uint8_t((a&0xf0u)|((a+6u)&15u));
                const bool adjustHigh=hi+(hi&1u)>5u;
                if(adjustHigh)a=uint8_t(a+0x60u);
                set(C,adjustHigh);
            }else set(C,(a&0x40u)!=0);
            break;
        }
        case Op::AXS:{const uint8_t operand=rd(address);
            const uint8_t lhs=uint8_t(a&x);const unsigned result=unsigned(lhs)-operand;
            x=uint8_t(result);set(C,lhs>=operand);nz(x);break;}
        case Op::LAX:a=x=rd(address);nz(a);break;
        case Op::LAS:a=x=sp=uint8_t(rd(address)&sp);nz(a);break;
        case Op::SAX:wr(address,uint8_t(a&x));break;
        case Op::AHX:case Op::SHX:case Op::SHY:case Op::TAS:{
            // High-byte mask uses the unindexed address. On a carry, the
            // common NMOS behaviour drives the masked data on ADH as well.
            // The indexed dummy read was already committed above.
            uint8_t source=inst.op==Op::SHX?x:inst.op==Op::SHY?y:uint8_t(a&x);
            if(inst.op==Op::TAS)sp=source;
            const uint8_t value=uint8_t(source&uint8_t((indexBase>>8)+1u));
            const uint16_t target=cross?uint16_t((uint16_t(value)<<8)|(address&255u)):address;
            wr(target,value);break;
        }
        case Op::SLO:case Op::RLA:case Op::SRE:case Op::RRA:{
            const uint8_t old=rd(address);
            wr(address,old); // NMOS 6502 dummy-write before modification
            Op shiftOp=inst.op==Op::SLO?Op::ASL:inst.op==Op::RLA?Op::ROL:inst.op==Op::SRE?Op::LSR:Op::ROR;
            const uint8_t result=shift(shiftOp,old);
            wr(address,result);
            if(inst.op==Op::SLO){a|=result;nz(a);}
            if(inst.op==Op::RLA){a&=result;nz(a);}
            if(inst.op==Op::SRE){a^=result;nz(a);}
            if(inst.op==Op::RRA)adder(result,false);
            break;
        }
        case Op::DCP:{const uint8_t old=rd(address);wr(address,old);const uint8_t result=uint8_t(old-1);wr(address,result);compare(a,result);break;}
        case Op::ISC:{const uint8_t old=rd(address);wr(address,old);const uint8_t result=uint8_t(old+1);wr(address,result);adder(result,true);break;}
        case Op::TAX:x=a;nz(x);break;case Op::TAY:y=a;nz(y);break;
        case Op::TSX:x=sp;nz(x);break;case Op::TXA:a=x;nz(a);break;
        case Op::TXS:sp=x;break;case Op::TYA:a=y;nz(a);break;
        default:break;
    }
    // RTI restores I before the interrupt poll; CLI and PLP do not.
    irqDefer=previousI&&!flag(Int)&&(inst.op==Op::CLI||inst.op==Op::PLP);
    // NMOS IRQ poll is on the penultimate CPU bus cycle (a taken
    // same-page branch instead polls before the operand fetch). CLI,
    // SEI and PLP update I after this poll; RTI restores it earlier.
    const bool pollI=(inst.op==Op::CLI||inst.op==Op::SEI||inst.op==Op::PLP)?previousI:flag(Int);
    irqPollValid=true;irqSampledSources=inst.op!=Op::BRK&&!pollI?bus.sampledIrqSources(earlyBranch):0;irqSampled=irqSampledSources!=0;
    // A late edge during BRK/IRQ/NMI survives until the handler polls it.
    // A normal instruction samples NMI at the same bus point as IRQ.
    if(inst.op!=Op::BRK && bus.pollNmi(earlyBranch))nmiPending=true;
    time+=bus.consumeSlowCycles();cycles+=time;bus.finishCpuInstruction();return time;
}
unsigned Cpu6502C::officialOpcodesImplemented(){
    // Preserve the public count of official SALLY instructions; unofficial
    // NMOS opcodes above are additional compatibility handlers.
    return 151u;
}
} // namespace cipher7800
