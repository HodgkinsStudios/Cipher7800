# Cipher7800 — Hardware accuracy

[Documentation index](README.md) · [Project README](../README.md)

## Recorded v0.3 verification

| Check | Result |
|---|---:|
| Synthetic regression suites | 99 / 99 |
| Public ABI exports (v1.16) | 62 / 62 |
| Legacy X11 GUI smoke tests | 3 / 3 |
| SDL2 desktop and native GTK/XTest integration | PASS |
| Synthetic NTSC/PAL framebuffer and PCM comparison | Identical to v0.2 |

The regression suites cover selected SALLY CPU, MARIA, RIOT, TIA, POKEY, cartridge, expansion and peripheral behavior. ABI and desktop checks verify software interfaces, not hardware accuracy.

## Evidence and reproduction

- [System completeness and accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md): historical v0.2 subsystem assessment and remaining hardware limitations.
- [Release verification](RELEASE_READINESS_v0.3.md): local v0.3 regression and integration results.
- [Build and usage](BUILD_AND_USAGE.md): developer builds, regression commands and diagnostic tools.
- [Core API](CORE_API.md): public interfaces and diagnostic access.

The v0.3 core and public headers remained unchanged from v0.2. Synthetic video and PCM comparisons covered 180 NTSC and 180 PAL frames. A comprehensive scored external diagnostic ROM register has not been established in the published evidence.

## Limitations

MARIA DLI/NMI delivery, SALLY/MARIA DMA ownership, CPU bus timing, cartridge and expansion coverage, TIA/POKEY analog response and physical peripheral behavior remain incomplete or unverified. These results do not establish a universal hardware accuracy percentage or physical-hardware certification.

The separate [game compatibility register](ROM_COMPATIBILITY.md) records historical startup results, not full-game playability.
