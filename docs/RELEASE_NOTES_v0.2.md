# Cipher7800 v0.2 — GitHub pre-release notes

**Status:** experimental source pre-release; see the GitHub Releases page for the published status.

Cipher7800 v0.2 is an update to HodgkinsStudios' Atari 7800 emulator for Linux. It combines a redesigned SDL2 desktop with substantial improvements to the independent C++17 emulation core.

## Highlights

- CipherSMS-style interface, native GTK file browsing, configurable controller input, fullscreen modes and speed controls.
- PNG screenshots, AVI capture, five replay-based save slots, R-key rewind, input movies and RAM cheats.
- Persistent NTSC/PAL BIOS imports, BIOS bypass and user-supplied High Score Cartridge firmware/SRAM support.
- Generalized CPU, MARIA, RIOT, TIA and POKEY improvements and additional cartridge/expansion mapping, including partial SOUPER, XBoard and XM, YM2151 FM and COVOX DAC.
- Separate emulator-only and developer build workflows, Code::Blocks workspace and C ABI v1.16 (62 exports).

## Requirements

Ubuntu/Linux on X11 or XWayland, C++17 toolchain, Xlib development headers, minizip, zlib, SDL2 runtime and GTK3 runtime. The legacy X11 frontend remains available. See the [build guide](BUILD_AND_USAGE.md).

## Build

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev libsdl2-2.0-0 libgtk-3-0t64
./build_emulator.sh
./bin/Cipher7800
```

Use `libgtk-3-0` where appropriate. No game ROM or BIOS image is supplied. Provide your own compatible media.

## Verification and scope

The source includes 99 automated regression suites, three legacy GUI smoke checks and a new SDL2 desktop smoke check. See the [release checklist](RELEASE_READINESS_CHECKLIST.md) for this candidate's actual local results. These are not a hardware conformance score. No commercial game is certified fully playable, and the [ROM compatibility assessment](ROM_COMPATIBILITY.md) records all 3,348 initial configurations across 1,674 files.

| Startup outcome | With BIOS | Without BIOS |
| --- | ---: | ---: |
| PASS | 1,341 (80.11%) | 1,457 (87.04%) |
| FAIL | 69 | 1 |
| UNVERIFIED | 261 | 213 |
| BAD DUMP | 2 | 2 |
| UNSUPPORTED | 1 | 1 |
| **Total** | **1,674** | **1,674** |

The [per-ROM CSV](ROM_COMPATIBILITY.csv) includes filenames, exact SHA-256 hashes, verdicts and frame counts. These are startup results, not a full-gameplay certification.

## Important known limitations

- MARIA DLI/NMI and SALLY bus ownership timing remain approximate; graphical issues remain in some titles.
- Audio output and peripheral behavior have not been fully measured against original hardware. Atari 2600 fallback is not a complete Atari 2600 emulator.
- Expansion and cartridge hardware support is partial. SOUPER BupChip audio/flash and parts of XM are not implemented.
- Save states and rewind reconstruct digital input history, not arbitrary instantaneous core snapshots. See the [desktop guide](DESKTOP_USER_GUIDE.md) for the limits; audio mute is global only.
- Linux only. Real controller, display and audible output testing is still required across target systems.

For more detail, see the [system accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

## Project rights and ongoing validation

The project license remains pending. Review the licensing and branding/distribution notices, limitations and unresolved outcomes in the [ROM compatibility assessment](ROM_COMPATIBILITY.md).
