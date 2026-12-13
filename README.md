<p align="center">
  <img src="assets/icons/Cipher7800_256.png" width="144" alt="Cipher7800 logo" />
</p>
<h1 align="center">Cipher7800</h1>
<p align="center"><strong>Atari 7800 emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/Cipher7800/releases/tag/v0.3"><img alt="Source version v0.3 (experimental)" src="https://img.shields.io/badge/version-v0.3-2563eb?style=flat-square" /></a>
  <img alt="Linux" src="https://img.shields.io/badge/platform-Linux-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/RELEASE_READINESS_v0.3.md"><img alt="Synthetic regressions 99 of 99" src="https://img.shields.io/badge/regressions-99%2F99-16803c?style=flat-square" /></a>
  <a href="docs/LICENSING.md"><img alt="License pending" src="https://img.shields.io/badge/license-pending-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/Cipher7800/releases/tag/v0.3"><strong>Download</strong></a> ·
  <a href="docs/DESKTOP_USER_GUIDE.md">User guide</a> ·
  <a href="docs/BUILD_AND_USAGE.md">Build from source</a> ·
  <a href="#documentation">Documentation</a> ·
  <a href="docs/RELEASE_NOTES_v0.3.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

Cipher7800 is an independent, experimental Atari 7800 emulator for Linux, developed by HodgkinsStudios. It combines a portable C++17 hardware core (`libCipher7800Core.so.1`) with an SDL2 desktop interface and an optional legacy X11 frontend. Development emphasizes reproducible hardware tests, accurate timing and support for a range of cartridge boards.

| BIOS startup (v0.2) | BIOS bypass startup (v0.2) | Synthetic regressions (v0.3) |
| :---: | :---: | :---: |
| **80.11%** (1,341 / 1,674) | **87.04%** (1,457 / 1,674) | **99 / 99** |

> [!IMPORTANT]
> Cipher7800 is an experimental pre-release, not a cycle-accurate or gameplay-certified emulator. The v0.3 desktop update retains the v0.2 core; the historical ROM sweep was not repeated. No commercial game is certified as fully playable.

## What's new in 0.3

- Redesigned six-menu desktop with CipherNES-style System, Light and Dark appearances, compact menus, status bar and optional Cairo text rendering.
- Unified seven-category Preferences, per-port controller configuration, keyboard menu navigation and host volume adjustment.
- Redesigned Atari hardware, RAM cheats, About and keyboard-shortcut panels; corrected tab hit testing and keyboard navigation.
- Consistent runtime storage and safe migration of legacy input settings.
- Preserved BIOS and High Score Cartridge handling, region and expansion selection, replay-based saves, rewind, TAS, captures and the legacy X11 fallback.

[Release notes](docs/RELEASE_NOTES_v0.3.md) · [Changelog](CHANGELOG.md) · [Verification results](docs/RELEASE_READINESS_v0.3.md)

## Desktop experience

Six compact menus, Light/Dark/System appearance, unified preferences, configurable keyboard and gamepad input, aspect-preserving and stretched fullscreen modes, replay states, rewind, screenshots and AVI capture.

<p align="center"><img src="assets/screenshots/dark-game.png" width="700" alt="Cipher7800 desktop in Dark appearance" /></p>

[Controller configuration](assets/screenshots/light-controller.png) · [Preferences](assets/screenshots/dark-preferences.png) · [Light appearance](assets/screenshots/light-game.png) · [Atari hardware settings](assets/screenshots/dark-hardware.png)

## Compatibility

| Status | Regional BIOS | BIOS bypass |
|---|---:|---:|
| PASS | 1,341 | 1,457 |
| FAIL | 69 | 1 |
| UNVERIFIED | 261 | 213 |
| BAD DUMP | 2 | 2 |
| UNSUPPORTED | 1 | 1 |
| ERROR | 0 | 0 |
| NOT TESTED | 0 | 0 |
| **Total** | **1,674** | **1,674** |
| **Confirmed startup share** | **80.11%** | **87.04%** |

The December 6, 2026 v0.2 assessment exercised 1,674 distinct A78 files in both modes, for **3,348 / 3,348 recorded configurations**. Across both modes, 1,340 ROMs passed in both, 118 passed in exactly one, and 216 had no confirmed pass. Rates include the entire inventory, including bad dumps and unsupported hardware.

A PASS indicates a recognizable title, menu, playfield or equivalent startup milestone, not complete gameplay. Each original file is identified by SHA-256; the initial headless test used idle input and a maximum of 600 emulated frames. A successful execution window alone is not a PASS, and UNVERIFIED entries are not counted as passes. Authentic BIOS rejection is distinguished from native execution failures in the register.

[Complete compatibility register](docs/ROM_COMPATIBILITY.md) · [CSV inventory and ROM hashes](docs/ROM_COMPATIBILITY.csv)

## Hardware accuracy

| Local v0.3 verification | Result |
|---|---:|
| Synthetic regression suites | **99 / 99** |
| Public core ABI exports (v1.16) | **62 / 62** |
| Legacy X11 GUI smoke tests | 3 / 3 |
| SDL2 desktop smoke and expanded interaction checks | PASS |
| Native GTK/XTest integration | PASS |
| Synthetic NTSC/PAL framebuffer and PCM comparison | Identical to v0.2 |

The regression suites cover selected CPU, MARIA, RIOT, TIA, POKEY, cartridge, expansion and peripheral behaviors. The unchanged core and public headers were checked during v0.3 release preparation. These are synthetic and local engineering results, not a universal hardware accuracy percentage or physical-hardware certification.

[System completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) · [Release readiness and verification](docs/RELEASE_READINESS_v0.3.md)

## Getting started

Download the v0.3 source archive from [Releases](https://github.com/HodgkinsStudios/Cipher7800/releases/tag/v0.3). The experimental pre-release is source-only; a precompiled Linux binary is not currently supplied. Extract the archive, open a terminal in its root and install the dependencies on Ubuntu 24.04:

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev \
  libsdl2-2.0-0 libgtk-3-0t64 libcairo2
./build_emulator.sh
./bin/Cipher7800
```

Use `libgtk-3-0` on older Ubuntu distributions. Cairo is optional; SDL2 and GTK3 are dynamically loaded. Linux with X11 or XWayland is the supported desktop target. Native Windows and macOS builds are not provided.

Open a legally obtained ROM or ZIP using **File → Open ROM**, or drag it onto the window. Launch with `--legacy-x11` as the sole argument for the previous interface (its chooser uses zenity or kdialog).

### BIOS and High Score Cartridge

Import your own 4 KiB NTSC or 16 KiB PAL firmware via **File → Import Atari 7800 BIOS**. The two images are stored separately and the matching one is selected according to cartridge or forced region; a single installed image remains a fallback. File imports infer region by size, not cryptographic validation. Explicit raw core BIOS loads override automatic selection until file import or saved-BIOS reload.

BIOS bypass starts a cartridge directly. To access the original PAL firmware's built-in Asteroids, start without a cartridge, enable BIOS and select PAL (Auto selects PAL when only PAL firmware is installed). With both images installed, cartridge-free Auto defaults to NTSC. Restart the application for an empty cartridge slot; no game extraction or synthetic cartridge is used.

Optional High Score Cartridge support requires user-provided firmware. Its SRAM persists on save, eject or normal exit; firmware attachment is session-specific.

No game ROMs, BIOS or HSC firmware are included. [Build and usage guide](docs/BUILD_AND_USAGE.md)

### Development builds

```bash
./build.sh                  # clean developer build and regression verification
make test                   # core regression suites
make check-abi              # ABI exports and dependencies
make gui-desktop-smoke      # SDL2 desktop smoke (Xvfb and Python 3)
python3 tools/check_release.py
```

The developer build also attempts the three legacy GUI tests when the required tools are installed. See the [build guide](docs/BUILD_AND_USAGE.md) for native GTK/XTest checks, Code::Blocks, diagnostic tools and incremental builds.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC/PAL Atari 7800; partial SALLY 6502C, MARIA, RIOT and TIA implementations | Six-menu SDL2 interface, System/Light/Dark themes and unified preferences |
| Selected linear, SuperGame, Activision/Absolute and POKEY cartridge boards | Keyboard/gamepad remapping, difficulty switches, automatic or explicit controller assignment |
| Partial original 512 KiB SOUPER mapping; selectable XBoard and XM reference models | Approximate mouse light gun and dual mouse paddles |
| Cartridge POKEY, YM2151 FM (ymfm OPM) and COVOX DAC | Host volume/mute, aspect-preserving scaling, fullscreen and AVI/PNG capture |
| Direct `.a78`, `.bin`, `.rom` and supported ZIP archives | Five replay save slots, bounded rewind, TAS input movies and RAM cheats |
| Regional BIOS import/bypass and optional High Score Cartridge with persistent SRAM | Separate shared core with C ABI v1.16, diagnostics and legacy X11 fallback |

ZIP decoding supports Store and Deflate with CRC checks; ambiguous archives are rejected. Loading a ROM successfully does not establish that its board or gameplay is fully supported. Unsupported boards are not silently accepted.

## Controls

| Action | Default |
| :--- | :--- |
| Port 1 directions / fire 1 / fire 2 | Arrows / Z / X |
| Port 2 directions / fire 1 / fire 2 | WASD / F / G |
| Console Select / Reset / Pause | F1 / F2 / P |
| Display mode cycle / fullscreen toggle | Esc / F11 |
| Save / load replay state / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind 60 frames / hold fast-forward | R / T |
| Open ROM / keyboard menu navigation | Ctrl+O / Ctrl+F1 |
| Configure keyboard or controller | Settings → Controller mapping |

Runtime data is stored under `~/.local/share/HodgkinsStudios/Cipher7800/` by default, including configuration, BIOS images, high scores, replay states, screenshots, videos, TAS movies and cheats. Absolute `XDG_DATA_HOME` and custom recording directories remain supported. See the [desktop user guide](docs/DESKTOP_USER_GUIDE.md) for menus, shortcuts and replay restrictions.

## Known limitations

- MARIA DLI/NMI delivery, SALLY/MARIA DMA and CPU bus timing remain incomplete. Robotron: 2084 has historically shown sparse or incomplete graphics.
- Cartridge and expansion board coverage is partial; SOUPER BupChip audio and flash are not implemented. TIA/POKEY analog sound remains uncalibrated with remaining digital timing gaps.
- NTSC/PAL fidelity, physical gamepads and hot-plug, light gun/paddle behavior, real desktop DPI and audible output require further verification.
- Replay saves and rewind reconstruct execution from recorded digital input, rather than serializing arbitrary core state. They are bounded to 36,000 frames and require an uninterrupted compatible session without HSC, analog peripherals or enabled cheats. Rewind reconstructs a point 60 frames earlier; TAS is input playback, not a frame editor.
- RAM cheats are restricted to byte writes in `$1800–$27FF` with BIOS bypass and supported native cartridges. Per-chip audio masking and arbitrary core snapshots remain deferred.
- Compatibility is startup-based, not full-game playability. No commercial ROMs or external firmware are supplied.

## Documentation

| Getting started | Technical reference |
|---|---|
| [Desktop user guide](docs/DESKTOP_USER_GUIDE.md) | [Core API](docs/CORE_API.md) |
| [Build and installation](docs/BUILD_AND_USAGE.md) | [System completeness and accuracy](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) |
| [v0.3 release notes](docs/RELEASE_NOTES_v0.3.md) | [ROM compatibility](docs/ROM_COMPATIBILITY.md) |
| [Changelog](CHANGELOG.md) | [Compatibility CSV](docs/ROM_COMPATIBILITY.csv) |
| [Contributing](CONTRIBUTING.md) | [Development history](docs/DEVELOPMENT_HISTORY.md) |
| [Security reporting](SECURITY.md) | [v0.3 verification history](docs/RELEASE_READINESS_v0.3.md) |
| [Licensing status](docs/LICENSING.md) | [Historical v0.2 release notes](docs/RELEASE_NOTES_v0.2.md) |

## Reporting issues

Please include the Cipher7800 version, Linux distribution, ROM SHA-256, NTSC/PAL region, BIOS or bypass mode, cartridge/expansion settings, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/Cipher7800/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

Cipher7800 benefits from independent audio implementations, shared desktop components and the Atari hardware documentation and preservation community.

| Project | Contribution |
| :--- | :--- |
| [ymfm](https://github.com/aaronsgiles/ymfm) — Aaron Giles | Vendored YM2151 OPM implementation; [BSD-3-Clause notice](src/core/ymfm/LICENSE). |
| [CipherNES](https://github.com/HodgkinsStudios/CipherNES) | Desktop visual style and optional Cairo renderer; [retained MIT notice](src/frontend/desktop/LICENSE-CipherNES.txt). |
| [CipherSMS](https://github.com/HodgkinsStudios/CipherSMS) | Adapted desktop UI, SDL2 declarations, chooser and capture components; [retained MIT notice](src/frontend/desktop/LICENSE-CipherSMS.txt). |

For additional dependency and attribution information, see [Licensing](docs/LICENSING.md).

## License

Copyright © 2026 HodgkinsStudios. **Cipher7800's project license is pending.** No open-source license grant should be inferred from public source availability. The retained third-party notices apply to their respective components and do not establish a license for the remainder of Cipher7800. See [licensing status](docs/LICENSING.md).

Atari and Atari 7800 are trademarks of their respective owners. Cipher7800 is an independent project and is not affiliated with, endorsed by or sponsored by Atari. Its emblem is independent emulator branding, not official Atari artwork.
