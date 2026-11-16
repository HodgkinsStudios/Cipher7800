<p align="center">
  <img src="assets/Cipher7800_Logo.png" alt="Cipher7800 retro Atari 7800 emulator emblem" width="340">
</p>

<h1 align="center">Cipher7800</h1>
<p align="center">
  <strong>An experimental Atari 7800 emulator for Linux</strong><br>
  C++17 · Portable shared core · Native X11 frontend · HodgkinsStudios
</p>

<p align="center">
  <strong>v0.1 — experimental source preview</strong> · Ubuntu/Linux · Core C ABI v1.9
</p>

---

**Cipher7800** is an in-development Atari 7800 emulator by **HodgkinsStudios**. Its emulation engine is built as a standalone C++17 shared library (`libCipher7800Core.so.1`) with a lightweight native X11 application. This repository includes the emulator, developer diagnostics, automated synthetic regression tests, and Code::Blocks workspace files.

> [!IMPORTANT]
> **Experimental release.** Cipher7800 is not cycle accurate and broad gameplay compatibility has **not** been established. Passing local regression tests confirms only the behavior those tests exercise. **No commercial games are currently certified as fully playable.** See the [system completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) before drawing conclusions about compatibility.

## Features at a glance

| Area | Current support |
| --- | --- |
| ROM files | Direct `.a78`, `.bin`, `.rom`; `.zip` containing a supported ROM (Store or Deflate) |
| Hardware emulation | SALLY 6502C, MARIA, RIOT, selected TIA features and cartridge POKEY audio — **partial implementations** |
| Cartridges | Selected linear, SuperGame, Activision/Absolute and supported POKEY board variants; unsupported boards are not silently accepted |
| Controls | Configurable keyboard; optional SDL2 gamepad detection and input mapping |
| Frontend | Native Linux/X11 UI, file picker, BIOS handling, reset, audio, input configuration |
| Developer interface | Separate shared core, stable major-version C ABI (v1.9, 41 public exports) |
| Verification | 48 synthetic regression suites, original GUI smoke, ZIP-loading GUI smoke and ABI export check |

Some features are approximate or unverified on physical hardware. ZIP loading means the archive is decoded and passed to the core; it **does not** guarantee that the included game is supported.

## Build and run on Ubuntu

The currently supplied frontend targets **Linux with X11 or XWayland**. Native Windows and macOS builds are not provided.

**1. Install build dependencies:**

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev
```

For graphical file browsing, install `zenity` or `kdialog`. Install `libsdl2-2.0-0` for optional gamepad support. These are runtime conveniences; Code::Blocks is optional.

**2. Build only the emulator:**

```bash
./build_emulator.sh
```

**3. Launch:**

```bash
./bin/Cipher7800
```

The emulator-only build produces `bin/Cipher7800` and the versioned shared library under `lib/`. No test executables or diagnostic programs are built. Use the File menu to load your own legally obtained ROM file or ZIP archive; a user-supplied BIOS may be selected separately. **No games or BIOS files are distributed with this repository.**

See the [detailed installation and usage guide](docs/BUILD_AND_USAGE.md) for supported controls, dependencies, file selection, ZIP behavior and Code::Blocks use.

## Building and testing for development

```bash
./build.sh
```

The developer script starts from a clean build, compiles the emulator plus optional diagnostic programs, runs the **48 included regression suites**, validates the **41 exported core symbols**, and attempts both GUI smoke tests when the necessary Xvfb tools are present.

For individual tasks:

```bash
make emulator             # application + shared core only
make test                 # automated regression suites
make check-abi            # inspect ABI exports and shared-library dependencies
make gui-smoke            # needs xvfb-run
make gui-zip-smoke        # needs xvfb-run and Python 3
make clean                # remove generated binaries and objects
```

**Local release-preparation verification:** 48/48 synthetic tests passed, both GUI smoke tests passed, and the core ABI remained v1.9 with 41 exports. These are not substitutes for measurements against original hardware. The GitHub CI workflow runs the Linux build/tests on pushes and pull requests; no CI pass is claimed until GitHub executes it.

## Project structure

```text
Cipher7800/
├── assets/                 Emblem and icon PNGs
├── docs/                   Build instructions, API guide, accuracy audit, release notes
├── include/cipher7800/     Public C ABI header
├── src/core/               Portable C++17 emulator core and ZIP cartridge loader
├── src/frontend/           Linux/X11 application, input, audio and gamepads
├── tests/                  Synthetic regression and GUI smoke test sources
├── tools/                  Diagnostic source and smoke-test helpers
├── Makefile                Build targets
├── build_emulator.sh       Minimal emulator-only build
├── build.sh                Complete developer build and verification
└── Cipher7800.workspace    Code::Blocks workspace (core + frontend)
```

Build output is confined to ignored `build/`, `bin/` and `lib/` folders.

## Accuracy and compatibility

The most important known limitations are **MARIA DLI/NMI delivery**, **SALLY/MARIA DMA and CPU bus timing**, **incomplete cartridge/expansion board coverage**, and **approximate TIA/POKEY sound**. Robotron: 2084 has historically shown sparse/incomplete graphics. PAL/NTSC fidelity, unusual input devices, actual controller hot-plug behavior and broad gameplay validation remain incomplete.

**Do not treat 48/48 synthetic test results as a universal emulator accuracy score.** A ROM successfully loading—or advancing many frames—does not establish correct gameplay.

Read the [full engineering audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for subsystem-by-subsystem implementation status, evidence, limitations and priorities.

## Documentation

- [Build & usage](docs/BUILD_AND_USAGE.md) — supported Linux setup, controls, ROM formats and both build workflows.
- [Core API](docs/CORE_API.md) — C ABI v1.9 integration and diagnostics.
- [System completeness & accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) — evidence-based hardware status and known defects.
- [Development history](docs/DEVELOPMENT_HISTORY.md) — major engineering milestones.
- [v0.1 release notes](docs/RELEASE_NOTES_v0.1.md) and [release checklist](docs/RELEASE_READINESS_CHECKLIST.md).
- [Contributing](CONTRIBUTING.md), [security reporting](SECURITY.md), [changelog](CHANGELOG.md), and [licensing status](docs/LICENSING.md).

## Project status and rights

This source is an **experimental preview**, not a compatibility-certified finished emulator. The project is not affiliated with, endorsed by, or sponsored by Atari. Atari and Atari 7800 names, imagery and associated marks belong to their respective owners; the logo is independent emulator branding and not official Atari artwork.

**Licensing is not yet finalized.** No open-source license grant should be inferred from the source being visible. See [Licensing](docs/LICENSING.md). Contributions should not assume any particular distribution license until the maintainer selects one.

© 2026 HodgkinsStudios. Project branding and code maintained by HodgkinsStudios.
