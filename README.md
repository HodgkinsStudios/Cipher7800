<p align="center">
  <img src="assets/Cipher7800_Logo.png" alt="Cipher7800 retro Atari 7800 emulator emblem" width="340">
</p>

<h1 align="center">Cipher7800</h1>
<p align="center">
  <strong>An experimental Atari 7800 emulator for Linux</strong><br>
  C++17 · Portable shared core · SDL2 desktop frontend · HodgkinsStudios
</p>

<p align="center">
  <strong>v0.3 — desktop overhaul (experimental release candidate)</strong> · Ubuntu/Linux · Core C ABI v1.16
</p>

---

**Cipher7800** is an in-development Atari 7800 emulator by **HodgkinsStudios**. Its emulation engine is built as a standalone C++17 shared library (`libCipher7800Core.so.1`) with a CipherNES-style SDL2 desktop application (and optional legacy X11 fallback). This repository includes the emulator, developer diagnostics, automated synthetic regression tests, and Code::Blocks workspace files.

> [!IMPORTANT]
> **Experimental release.** Cipher7800 is not cycle accurate and broad gameplay compatibility has **not** been established. Passing local regression tests confirms only the behavior those tests exercise. **No commercial games are certified as fully playable. The historical v0.2 startup assessment recorded 3,348/3,348 configurations; it was not rerun for this UI-only update.** See the [system completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) before drawing conclusions about compatibility.

## Desktop preview

| Dark appearance | Light appearance |
|---|---|
| ![Dark desktop](assets/screenshots/dark-game.png) | ![Light preferences](assets/screenshots/light-preferences.png) |
| ![Dark preferences](assets/screenshots/dark-preferences.png) | ![Light controller configuration](assets/screenshots/light-controller.png) |

## Features at a glance

| Area | Current support |
| --- | --- |
| ROM files | Direct `.a78`, `.bin`, `.rom`; `.zip` containing a supported ROM (Store or Deflate) |
| Hardware emulation | SALLY 6502C, MARIA, RIOT, selected TIA features, cartridge POKEY audio, YM2151 FM (vendored ymfm OPM), and COVOX DAC — **partial implementations** |
| Cartridges | Selected linear, SuperGame, Activision/Absolute and supported POKEY board variants; original 512 KiB SOUPER memory mapping (partial: no BupChip audio or flash); direct YM2151 and COVOX cartridge mapping; separately selectable XBoard and later XM (partial reference models); optional High Score Cartridge ROM and battery SRAM; unsupported boards are not silently accepted |
| Controls | Configurable keyboard; optional SDL2 gamepad detection and input mapping; both difficulty switches; optional mouse light gun and dual mouse paddles (approximate optical/RC models) |
| Frontend | SDL2 six-menu desktop, CipherNES-style System/Light/Dark themes, unified Preferences, host volume, GTK3 chooser, input remapping, fullscreen, capture, replay states, rewind, input movies, bounded RAM cheats; legacy X11 fallback |
| Developer interface | Separate shared core, stable major-version C ABI (v1.16, 62 public exports) |
| Verification | 99 automated regression suites, three legacy GUI checks, SDL desktop smoke test and ABI export check; optional GTK integration test |

Some features are approximate or unverified on physical hardware. ZIP loading means the archive is decoded and passed to the core; it **does not** guarantee that the included game is supported.

## Build and run on Ubuntu

The currently supplied frontend targets **Linux with X11 or XWayland**. Native Windows and macOS builds are not provided.

**1. Install build dependencies:**

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev libsdl2-2.0-0 libgtk-3-0t64 libcairo2
```

SDL2 is required for the new desktop; optional Cairo (`libcairo2`) provides antialiased system fonts; GTK3 provides its native chooser (`libgtk-3-0` on older Ubuntu versions). The optional legacy X11 frontend uses `zenity` or `kdialog`. Code::Blocks is optional.

**2. Build only the emulator:**

```bash
./build_emulator.sh
```

**3. Launch:**

```bash
./bin/Cipher7800
```

The emulator-only build produces `bin/Cipher7800` and the versioned shared library under `lib/`. No test executables or diagnostic programs are built. Use the File > Open ROM to load your own legally obtained ROM file or ZIP archive; a user-supplied BIOS may be selected separately. **No games or BIOS files are distributed with this repository.**

You may import both a user-owned 4 KiB NTSC BIOS and 16 KiB PAL BIOS using **File → Import Atari 7800 BIOS**. Persistent imports are retained separately and the matching firmware is selected on reset according to the cartridge header or forced console timing. A single installed image is retained as the legacy fallback. Raw memory BIOS loads through the core API explicitly override automatic selection until a file import or saved-BIOS reload. Region inference for persistent BIOS files is size-based, not cryptographic validation.

The original 16 KiB PAL firmware can also boot its built-in Asteroids game without a cartridge. Start the emulator without loading a cartridge, enable BIOS, and select PAL timing (Auto also selects PAL when only PAL firmware is installed). If both BIOS images are installed, the cartridge-free Auto default is NTSC; choose PAL explicitly. No Asteroids ROM extraction or synthetic cartridge is used. Restart the application to return to an empty cartridge slot.

See the [desktop user guide](docs/DESKTOP_USER_GUIDE.md) and [detailed installation and usage guide](docs/BUILD_AND_USAGE.md) for supported controls, dependencies, file selection, ZIP behavior and Code::Blocks use.

## Building and testing for development

```bash
./build.sh
```

The developer script starts from a clean build, compiles the emulator plus optional diagnostic programs, runs the **99 included regression suites**, validates the **62 exported core symbols**, and attempts all three legacy GUI smoke tests and the SDL desktop smoke test when the necessary Xvfb tools are present.

For individual tasks:

```bash
make emulator             # application + shared core only
make test                 # automated regression suites
make check-abi            # inspect ABI exports and shared-library dependencies
make gui-smoke            # needs xvfb-run
make gui-zip-smoke        # needs xvfb-run and Python 3
make gui-hsc-smoke        # needs xvfb-run and Python 3
make gui-desktop-smoke    # SDL2 runtime, Xvfb and Python 3
xvfb-run -a -s "-screen 0 1600x1000x24" python3 tools/desktop_release_smoke.py
make clean                # remove generated binaries and objects
```

**Local v0.3 verification:** 99/99 suites, 62 ABI exports, three legacy GUI checks, SDL desktop and native GTK integration, plus keyboard/tab/persistence checks. Synthetic NTSC and PAL frame and PCM hashes match v0.2. Physical hardware checks remain pending.

**Local release-preparation verification:** see the [release checklist](docs/RELEASE_READINESS_v0.3.md) for the clean-build results. Tests are not substitutes for measurements against original hardware.

## Project structure

```text
Cipher7800/
├── assets/                 Emblem and icon PNGs
├── docs/                   Build instructions, API guide, accuracy audit, release notes
├── include/cipher7800/     Public C ABI header
├── src/core/               Portable C++17 emulator core and ZIP cartridge loader
├── src/frontend/           SDL2 desktop and legacy X11 application, input, audio and gamepads
├── tests/                  Synthetic regression and GUI smoke test sources
├── tools/                  Diagnostic source and smoke-test helpers
├── Makefile                Build targets
├── build_emulator.sh       Minimal emulator-only build
├── build.sh                Complete developer build and verification
└── Cipher7800.workspace    Code::Blocks workspace (core + frontend)
```

Build output is confined to ignored `build/`, `bin/` and `lib/` folders.

## Accuracy and compatibility

The most important known limitations are **MARIA DLI/NMI delivery**, **SALLY/MARIA DMA and CPU bus timing**, **incomplete cartridge/expansion board coverage**, and **uncalibrated TIA/POKEY analog sound and remaining digital timing gaps**. Robotron: 2084 has historically shown sparse/incomplete graphics. PAL/NTSC fidelity, unusual input devices, actual controller hot-plug behavior and broad gameplay validation remain incomplete.

**Do not treat regression results as a universal emulator accuracy score.** A ROM successfully loading—or advancing many frames—does not establish correct gameplay.

The [ROM compatibility assessment](docs/ROM_COMPATIBILITY.md) lists exact ROM SHA-256 hashes and separate BIOS/bypass startup verdicts; its [CSV inventory](docs/ROM_COMPATIBILITY.csv) contains exact filenames, hashes, frame counts and verdict notes. All 1,674 ROM files were tested in both boot modes in v0.2; v0.3 retains the identical core.

| Startup result | BIOS | Bypass |
| --- | ---: | ---: |
| PASS | 1,341 | 1,457 |
| FAIL | 69 | 1 |
| UNVERIFIED | 261 | 213 |
| BAD DUMP | 2 | 2 |
| UNSUPPORTED | 1 | 1 |
| **Total tested** | **1,674** | **1,674** |

Confirmed startup: 1,341/1,674 with BIOS (80.11%) and 1,457/1,674 without BIOS (87.04%). The initial sweep used a maximum of 600 emulated frames with idle input; unresolved cases are not counted as passes. Startup only, not full gameplay certification.

Read the [full engineering audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for subsystem-by-subsystem implementation status, evidence, limitations and priorities.

## Documentation

- [Build & usage](docs/BUILD_AND_USAGE.md) — supported Linux setup, controls, ROM formats and both build workflows.
- [Desktop user guide](docs/DESKTOP_USER_GUIDE.md) — menus, controls, replay and capture features.
- [Core API](docs/CORE_API.md) — C ABI v1.16 integration and diagnostics.
- [ROM compatibility assessment](docs/ROM_COMPATIBILITY.md) — historical v0.2 startup results, exact hashes and separate boot modes.
- [System completeness & accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) — evidence-based hardware status and known defects.
- [Development history](docs/DEVELOPMENT_HISTORY.md) — major engineering milestones.
- [v0.3 release notes](docs/RELEASE_NOTES_v0.3.md) and [v0.3 release checklist](docs/RELEASE_READINESS_v0.3.md); [historical v0.2 release notes](docs/RELEASE_NOTES_v0.2.md).
- [Contributing](CONTRIBUTING.md), [security reporting](SECURITY.md), [changelog](CHANGELOG.md), and [licensing status](docs/LICENSING.md).

## Project status and rights

This source is an **experimental preview**, not a compatibility-certified finished emulator. The project is not affiliated with, endorsed by, or sponsored by Atari. Atari and Atari 7800 names, imagery and associated marks belong to their respective owners; the logo is independent emulator branding and not official Atari artwork.

**Licensing is not yet finalized.** No open-source license grant should be inferred from the source being visible. See [Licensing](docs/LICENSING.md). Contributions should not assume any particular distribution license until the maintainer selects one.

© 2026 HodgkinsStudios. Project branding and code maintained by HodgkinsStudios.
