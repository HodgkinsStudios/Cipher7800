// NMOS interrupt vector selection and NMI poll edges, independent of ROMs.
#include "core/MemoryBus.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace cipher7800;
struct Rig {
    std::array<uint8_t,4096> ram{};
    Tia tia; Maria maria; Riot6532 riot; BiosStore bios; Cartridge cart;
    MemoryBus bus{ram,tia,maria,riot,bios,cart}; Cpu6502C cpu;
    Rig(bool irq=false){
        std::vector<uint8_t> rom(32768,0xea);
        rom[0]=irq?0xea:0x00; rom[1]=0xea;
        rom[0x7ffa]=0x00;rom[0x7ffb]=0x90;
        rom[0x7ffc]=0x00;rom[0x7ffd]=0x80;
        rom[0x7ffe]=0x00;rom[0x7fff]=0xa0;
        std::string err; assert(cart.loadMemory(rom.data(),rom.size(),"synthetic NMI",err));
        cpu.reset(0x8000); if(irq){cpu.status=0x20;cpu.irqLine=true;}
    }
    unsigned run(unsigned split,unsigned edge){
        unsigned slots=split?split:64,total=0;
        bus.setCpuClock([&](unsigned n){const unsigned used=std::min(n,slots);
            for(unsigned i=0;i<used;++i)if(++total==edge)bus.raiseNmiEdge();
            slots-=used;return used;});
        const auto snapshot=cpu;
        unsigned ticks=0;
        for(;;){try{ticks=cpu.step(bus);break;}catch(const MemoryBus::WindowEnd&){cpu=snapshot;slots=split;}}
        bus.setCpuClock({});assert(ticks==total);return ticks;
    }
};
int main(){
    unsigned cases=0;
    for(bool irq:{false,true})for(unsigned split=0;split<=7;++split)for(unsigned edge=0;edge<=7;++edge){
        Rig r(irq);assert(r.run(split,edge)==7);
        const bool early=edge&&edge<=4;
        assert(r.cpu.pc==(early?0x9000:0xa000));
        assert(r.cpu.sp==0xfa);
        assert(r.bus.read(0x1fd)==0x80);
        assert(r.bus.read(0x1fc)==(irq?0:2));
        assert((r.bus.read(0x1fb)&0x10)==(irq?0:0x10));
        assert(!r.cpu.nmiPending);
        // A late edge does not nest until the first handler instruction polls.
        assert(r.run(0,0)==2);
        assert(r.cpu.nmiPending==(edge>=5));
        if(edge>=5){assert(r.run(0,0)==7);assert(r.cpu.pc==0x9000);}
        ++cases;
    }
    // Edge arriving during a halted CPU bus window after 3 committed cycles
    // redirects BRK. After four committed cycles the vector choice is frozen.
    for(unsigned cutoff:{3u,4u,5u,6u}){
        Rig r;unsigned slots=cutoff;
        r.bus.setCpuClock([&](unsigned n){unsigned used=std::min(n,slots);slots-=used;return used;});
        const auto saved=r.cpu;
        try{r.cpu.step(r.bus);assert(false);}catch(const MemoryBus::WindowEnd&){r.cpu=saved;}
        r.bus.raiseNmiEdge();slots=8;
        assert(r.cpu.step(r.bus)==7);r.bus.setCpuClock({});
        assert(r.cpu.pc==(cutoff==3?0x9000:0xa000));
        assert(r.run(0,0)==2);assert(r.cpu.nmiPending==(cutoff!=3));++cases;
    }
    // Ordinary two-cycle instructions poll on their first access, not the last.
    for(unsigned edge:{1u,2u}){
        Rig r;r.cpu.pc=0x8001;assert(r.run(1,edge)==2);
        assert(r.cpu.nmiPending==(edge==1));
        if(edge==2){assert(r.run(1,0)==2);assert(r.cpu.nmiPending);}
        assert(r.run(1,0)==7);assert(r.cpu.pc==0x9000);++cases;
    }
    // Reset discards an unserviced edge and any previous vector decision.
    {Rig r;r.bus.raiseNmiEdge();r.bus.reset();r.cpu.pc=0x8001;assert(r.run(0,0)==2);assert(!r.cpu.nmiPending);++cases;}
    std::printf("PASS CP73 NMOS NMI vector selection / poll / replay: %u cases\n",cases);
}
