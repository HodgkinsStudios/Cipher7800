# Cipher7800 — Build & Usage Guide

**Project:** HodgkinsStudios Cipher7800 · **Status:** experimental v0.1 source candidate · **Language:** C++17 · **Target:** Ubuntu/Linux with X11 or XWayland · **IDE:** Code::Blocks optional.

The emulator consists of the independent `libCipher7800Core.so.1` shared library and an X11 frontend. The core does not directly link X11 or SDL2; the frontend dynamically uses SDL2 for optional gamepad input. The core's public C header is `include/cipher7800/core_api.h`.

## Build prerequisites (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev python3 xvfb
```

For use rather than compilation, install the corresponding runtime `libx11-6`, `libminizip1`, and `zlib1g` packages. Install `zenity` (GNOME) or `kdialog` (KDE) for native file chooser dialogs. For optional controller support install `libsdl2-2.0-0`. Audio is optional and may depend on the host audio system. Ubuntu package names may vary by version.

## Build only the emulator (recommended for normal users)

```bash
./build_emulator.sh
./bin/Cipher7800
```

`build_emulator.sh` starts by removing generated `build/`, `bin/`, and `lib/`; it compiles **only** `bin/Cipher7800` plus `lib/libCipher7800Core.so.1.0.0` and its linker/soname symlinks. It does **not** compile diagnostic CLI programs, test executables or GUI smoke helpers. Use `JOBS=4 ./build_emulator.sh` to limit parallelism. Run it from any working directory.

For an incremental build without cleaning, use `make emulator` or simply `make`. For core-only, use `make core`; for frontend+core, use `make frontend`.

## Build and verify the full development toolchain

```bash
./build.sh
```

This performs a clean build of the emulator, four optional diagnostic programs, GUI smoke helpers, **all 48 automated regression suites**, an ABI/export check, and Xvfb GUI smoke checks (provided `xvfb-run` and Python 3 are present). Generated binaries stay in ignored `bin/`, `lib/` and `build/`; none are shipped in the source ZIP.

Manual equivalents:

```bash
make emulator dev-tools
make test
make check-abi
make gui-smoke gui-zip-smoke
make clean
```

Use `JOBS=4 ./build.sh` to control parallel compilation. `make gui-zip-smoke` creates its own **synthetic** ZIP outside the repository. A Linux/X11 build check is not equivalent to validated macOS, Windows or actual hardware accuracy.

## Running

Launch with `./bin/Cipher7800` from the project root. The executable locates the core via its embedded relative ELF RUNPATH. A compatible X11/XWayland display is required; optional audio may be suppressed via `CIPHER7800_NO_AUDIO=1 ./bin/Cipher7800`.

**File menu:** Load Atari 7800 ROM, Load Atari 7800 BIOS, Reset, Boot without BIOS toggle, fixed Bank6 cartridge override toggle, Exit. Use the manual Bank6 toggle **only for known compatible boards/headers**; it is not a universal mapper fix.

**Config → Input:** Open the input-configuration window; keyboard and optional SDL2 gamepad mappings, Save, Reset Defaults, Return. Gamepad/keyboard selection is automatic per connected port; actual physical device behavior has not been certified on every system. Settings persist under user-specific local configuration paths.

**ROM formats:** `.a78`, `.bin`, `.rom`, and `.zip` (case-insensitive ZIP extension). ZIP Store and Deflate are supported via minizip; only one unambiguous ROM should be present. If one `.a78` and one `.bin` are present, `.a78` takes precedence. CRC errors, invalid archives, oversized ROMs and ambiguous candidates are rejected. ZIPs are opened in memory and not extracted to the filesystem.

**BIOS:** User-provided BIOS files can be imported and stored in the user's application-data directory. No BIOS or copyrighted game ROMs are included. A game that loads successfully can still be visually inaccurate, unsupported by its cartridge mapper, or unplayable.

## Project layout

| Path | Purpose |
|---|---|
| `src/core/` | Portable emulator systems and cartridge/ZIP loaders |
| `src/frontend/`, `src/main.cpp` | Linux X11 UI, optional audio and SDL2 gamepad interface |
| `include/cipher7800/core_api.h` | Stable C ABI declaration (v1.9; 41 exports) |
| `Makefile`, `build*.sh` | Incremental targets and two clean-build workflows |
| `Cipher7800.workspace`, `Cipher7800_Core.cbp`, `Cipher7800_Frontend.cbp` | Separate Code::Blocks core/frontend projects |
| `tests/` | Source for all 48 synthetic regression suites and GUI smoke probes |
| `tools/` | Diagnostic source and GUI test harness |
| `docs/` | Build/API reference, completeness audit, history and Drive handoff policy |
| `assets/` | GitHub README emblem and application icon PNG variants |
| `.github/` | Linux CI and issue/PR templates |
| `checkpoint.num` | Internal two-byte big-endian source checkpoint identifier (not a release version) |

**Code::Blocks:** Open `Cipher7800.workspace`. Both contained projects delegate to the Makefile, so the normal frontend target produces the emulator; core target produces the library. `build.sh` is the separate full testing workflow.

## Accuracy warning

This is currently a research/experimental implementation. **0 games are certified fully playable** and no independently measured global accuracy percentage exists. Consult [System Completeness & Accuracy Audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) before making release claims.

For the GitHub source overview see [README.md](../README.md). See [v0.1 release notes](RELEASE_NOTES_v0.1.md) for the experimental scope.
