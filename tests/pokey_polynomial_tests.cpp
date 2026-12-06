// CP14: POKEY mode-bit decoding and RANDOM 17/9-bit selection.
// No game ROMs, audio samples, or external assets.
#include "core/Pokey.hpp"
#include <cassert>
#include <cstdio>
using cipher7800::Pokey;
int main(){
    Pokey p; p.reset();
    // Holding the clock constant while switching AUDCTL[7] selects
    // between two independent machine-clocked polynomial generators.
    p.tick(317);
    const auto longRandom=p.read(10);
    p.write(8,0x80);
    const auto shortRandom=p.read(10);
    assert(longRandom!=shortRandom);
    p.write(8,0);
    assert(p.read(10)==longRandom);
    p.reset();p.tick(317);
    assert(p.read(10)==longRandom); // deterministic reset sequence
    // AUDC pure tone takes precedence over POLY4 and is gated by
    // poly5 only when NOTPOLY5 is clear.
    Pokey tone,noise;
    tone.reset();noise.reset();
    tone.write(0,0);tone.write(1,0xa8); // pure, no poly5 gate, volume 8
    noise.write(0,0);noise.write(1,0xc8); // poly4, no poly5 gate, volume 8
    tone.write(9,0);noise.write(9,0);
    unsigned different=0;
    for(unsigned t=0;t<3000;t++){
        tone.tick(1);noise.tick(1);
        different+=tone.mixedAmplitude()!=noise.mixedAmplitude();
    }
    assert(different>100);
    // Distortion 0x2 and 0x6 are both pure tones gated by poly5;
    // POLY4 is irrelevant whenever PURE is set.
    Pokey gatedA,gatedB;gatedA.reset();gatedB.reset();
    gatedA.write(0,3);gatedB.write(0,3);
    gatedA.write(1,0x28);gatedB.write(1,0x68);
    for(unsigned t=0;t<4096;t++){
        gatedA.tick(1);gatedB.tick(1);
        assert(gatedA.mixedAmplitude()==gatedB.mixedAmplitude());
    }
    // AUDF+4 on an unjoined 1.79MHz channel, and +7 on a joined
    // 16-bit 1.79MHz pair. STIMER starts both divider paths in phase.
    Pokey fastChannel;fastChannel.reset();
    fastChannel.write(8,0x40);fastChannel.write(0,0);
    fastChannel.write(1,0xaf);fastChannel.write(9,0);
    fastChannel.tick(4); // delayed STIMER reload
    const int first=fastChannel.mixedAmplitude();
    fastChannel.tick(3);
    assert(fastChannel.mixedAmplitude()==first);
    fastChannel.tick(1);
    assert(fastChannel.mixedAmplitude()!=first);
    Pokey joined;joined.reset();
    joined.write(8,0x50);joined.write(0,0);joined.write(2,0);
    joined.write(3,0xaf);joined.write(9,0);
    joined.tick(4); // delayed STIMER reload
    const int joinedFirst=joined.mixedAmplitude();
    joined.tick(6);assert(joined.mixedAmplitude()==joinedFirst);
    joined.tick(1);assert(joined.mixedAmplitude()!=joinedFirst);
    std::printf("PASS CP14 POKEY: 17/9-bit RANDOM, poly5 gate, pure and poly4 wave modes (%u distinct samples)\n",different);
}
