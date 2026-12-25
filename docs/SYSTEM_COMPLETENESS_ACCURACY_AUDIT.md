# Cipher7800 — System completeness and accuracy — historical v0.2

[Documentation index](README.md) · [Project README](../README.md)

**HodgkinsStudios · v0.2 experimental source — engineering review**  
Review date: 2026-12-06 (America/Toronto)

For later v0.3 verification and reproduction links, see [hardware accuracy](ACCURACY.md).

## Executive assessment

Cipher7800 is a working experimental Atari 7800 implementation with a separately buildable C++17 shared core and SDL2 desktop. Hardware coverage has expanded significantly since v0.1. It is not cycle-accurate, and no universal accuracy percentage or full-gameplay certification is claimed.

## Scope, method, and evidence standard

This assessment consolidates the implemented hardware behavior and known limitations from the current source and retained synthetic regression fixtures. A passing regression is evidence for that specific modeled scenario, not proof of exact physical behavior. Independent timing measurements and real-device validation remain necessary. The [ROM compatibility assessment](ROM_COMPATIBILITY.md) documents the current release-specific startup results (1,674 ROM files, all 3,348 initial configurations recorded).

## Component-by-component findings

| Component | Current implementation | Remaining limitations |
|---|---|---|
| SALLY CPU | NMOS instructions, decimal arithmetic, stack and interrupt behavior; resumable mapped bus access windows. | Exact PHI2, HALT/RDY, DMA ownership and slow I/O electrical timing. |
| MARIA | Display-list and DLL handling, direct/indirect graphics, line RAM, raster palette changes, holey DMA, DMA budget boundaries and regional timing. | Physical DMA phase, DLI/NMI edge and late writes, exact status transitions and palette calibration. |
| RIOT | RAM, timer/prescaler, DDR, port readback, PA7 edges and IRQ behavior. | Physical pin/clock edges, floating bus and simultaneous edge behavior. |
| BIOS / memory decode | Authentic user-supplied firmware, persistent NTSC/PAL selection, PAL BIOS-only execution, INPTCTRL gating and direct boot. | Arbitrary BIOS revisions, reset and open-bus timing; 2600 fallback is partial, not a full Atari 2600 emulator. |
| TIA / controllers | Selected input behavior, digital two-channel audio and integration, joystick/difficulty, light gun and paddles. | TIA video, analog sound, optical sensor and paddle calibration; actual devices require testing. |
| POKEY | Linked dividers, IRQ, RNG, serial transmit/receive and external clock model, noise phase, delayed digital high-pass and time-weighted PCM. | Shared 9/17-bit switching behavior, timer/sample phase, silicon latch timing, analog output and actual serial peripherals. |
| Cartridge mapping | Conventional ROM, SuperGame, Activision/Absolute, selected bankset and A78 v4 board variants; original SOUPER memory mapping. | SOUPER BupChip and flash; unusual or incomplete dumps and unknown boards; specialized development cartridges not supported. |
| HSC / XBoard / XM | Original HSC firmware and persistent SRAM, distinct expansion memory/audio profiles and selected control-lock behavior. | Complete XM flash, PIA, banking and electrical revision differences; board-level validation. |
| YM2151 / COVOX | Vendored ymfm OPM integration, FM resampling, selected interrupt wiring and DAC timing. | Physical clocks, filters, panning and analog gain calibration. |
| Desktop / API | SDL2 desktop, native chooser, keyboard/gamepad, capture, replay, cheats and legacy X11 fallback; C ABI v1.16. | Real device and audible playback tests, instantaneous snapshots and individual audio-channel control. |

### Source-backed technical notes

Core hardware is implemented in `src/core/`; public integration uses `include/cipher7800/core_api.h`. The retained regression fixtures in `tests/` cover specific CPU, DMA, raster, timer, audio, firmware and mapper scenarios. Original firmware execution is kept distinct from direct cartridge boot. SOUPER memory mapping does not imply complete SOUPER board emulation. Host replay features do not serialize arbitrary core state.

## Known externally observable limitations

- Some titles can show incomplete graphics or fail to progress; graphics corruption affecting Rampart, Sentinel and Robotron remains a research priority.
- Authentic BIOS can reject unsigned or region-inappropriate images. Invalid dumps and missing peripherals are not automatically emulator defects.
- The audio path is a digital model with uncalibrated analog fidelity. The desktop exposes the mixed PCM stream and global mute only.
- Controller and display behavior across real Linux installations has not been comprehensively verified.

## Verification matrix and limits

| Verification | Evidence provided by the source |
|---|---|
| Core regression | 99 suites exercised by `make test` |
| ABI | 62 exported functions, ABI v1.16; `make check-abi` |
| Legacy GUI | Launch, ZIP load, HSC persistence |
| SDL desktop | Synthetic ROM/ZIP, panel rendering, replay, rewind, input movies, PNG/AVI capture and binding persistence |
| Native chooser | Optional GTK/XTest harness for firmware, ROM and HSC import and fullscreen cycling |
| Release-specific compatibility | All 3,348 initial configurations recorded: 1,341 BIOS and 1,457 bypass startup passes; see [ROM compatibility assessment](ROM_COMPATIBILITY.md); no historical verdicts substituted |
| Physical hardware | Independent conformance measurements remain pending |

See the [release checklist](RELEASE_READINESS_CHECKLIST.md) for actual clean-build results.

## Prioritized correctness work for v0.2 onward

| Priority | Work item | Required evidence |
|---|---|---|
| P0 | MARIA DLI/NMI and SALLY DMA bus-phase timing | Independent timing traces and targeted regression preservation |
| P0 | Investigate remaining rendering and native execution failures | Reproducible traces, generic hardware fixes, regional regression checks |
| P1 | POKEY/TIA timing and analog calibration | Measured output and register/sample comparisons |
| P1 | Expansion board completeness | Board-specific documentation, synthetic fixtures and actual board validation |
| P2 | Real input/audio and host presentation | Reproducible device tests on target Linux systems |
| P2 | Extended compatibility review | Longer startup trials, controller/peripheral tests, unresolved configurations and separately documented gameplay evidence |

## Pre-release decision

Appropriate label: **Cipher7800 v0.2 — experimental emulator source preview**. Not appropriate: cycle-exact, fully hardware-compatible, or universally playable. Publication requires maintainer approval and a licensing decision.

## Technical references

- [Atari 7800 Software Guide](https://7800.8bitdev.org/index.php/7800_Software_Guide)
- [Atari 7800 Hardware Interfacing Guide for Programmers](https://7800.8bitdev.org/index.php/Atari_7800_Hardware_Interfacing_Guide_For_Programmers)
- [7800 platform register notes](https://8bitworkshop.com/docs/platforms/atari7800/index.html)
- [ymfm upstream](https://github.com/aaronsgiles/ymfm)

These references describe expected hardware behavior; the audit does not claim full conformance to them.
