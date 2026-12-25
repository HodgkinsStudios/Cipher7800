# Cipher7800 — Build and installation

[Documentation index](README.md) · [Project README](../README.md)

**Project:** HodgkinsStudios Cipher7800 · **Status:** experimental v0.3 source release · **Language:** C++17 · **Target:** Ubuntu/Linux with X11 or XWayland · **IDE:** Code::Blocks optional.

The emulator consists of the independent `libCipher7800Core.so.1` shared library and the SDL2 desktop frontend. The original X11 application is an optional fallback. The core does not directly link X11 or SDL2; the public C header is `include/cipher7800/core_api.h`.

## Build prerequisites (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev
sudo apt install libsdl2-2.0-0 libgtk-3-0t64 libcairo2
```

Use `libgtk-3-0` on distributions that do not provide `libgtk-3-0t64`. SDL2 and GTK3 are loaded dynamically, so their development headers are not required. The legacy frontend uses `zenity` or `kdialog` for file selection. To run the GUI tests install `xvfb`, `xauth`, and `python3`; the optional native chooser test also needs `python3-xlib`.

## Build only the emulator (recommended for normal users)

```bash
./build_emulator.sh
./bin/Cipher7800
```

The script cleans generated `build/`, `bin/`, and `lib/` directories first and builds only the application and versioned shared library. Use `JOBS=4 ./build_emulator.sh` to limit parallelism. `make emulator` performs an incremental build; `make core` builds only the shared core.

## Build and verify the full development toolchain

```bash
./build.sh
```

The developer script performs a clean build of the emulator and five optional diagnostics, runs all 99 automated regression suites and the ABI audit, and attempts the three legacy GUI smoke tests and SDL desktop smoke test if Xvfb and Python are installed. Test fixtures generate synthetic media in temporary directories. The optional native chooser test is run separately.

```bash
make emulator dev-tools
make test
make check-abi
make gui-smoke gui-zip-smoke gui-hsc-smoke gui-desktop-smoke
xvfb-run -a -s "-screen 0 1600x1000x24" python3 tools/desktop_native_smoke.py
xvfb-run -a -s "-screen 0 1600x1000x24" python3 tools/desktop_release_smoke.py
python3 tools/check_release.py
make clean
```

Use `JOBS=4 ./build.sh` to control parallel compilation. Generated binaries are confined to `build/`, `bin/`, `lib/` and are not shipped in the source ZIP.

## Running

Launch `./bin/Cipher7800` from the project root, optionally passing a ROM path. The application locates its core using an embedded relative ELF RUNPATH. Use `--legacy-x11` as the only argument to launch the original interface. Set `CIPHER7800_NO_AUDIO=1` to disable host audio.

- **ROM files:** File → Open ROM accepts `.a78`, `.bin`, `.rom`, and ZIP archives (Store/Deflate, CRC checked, bounded decoding). When an archive contains one `.a78` and one `.bin`, the `.a78` takes precedence; ambiguous archives are rejected. ROMs are not extracted to disk.
- **BIOS:** Import a user-owned raw 4 KiB NTSC or 16 KiB PAL BIOS via File → Import Atari 7800 BIOS. Persistent imports are selected by region; use Boot without BIOS for direct cartridge startup. This does not change the ROM or fake authentication. For the built-in PAL game, launch without a cartridge and choose PAL with the matching firmware enabled.
- **Hardware:** Settings → Atari 7800 hardware selects Auto/NTSC/PAL, expansion Auto/None/XBoard/XM, mapper policy and difficulty switches. Choose header-only mapping for strict tests, and explicit Bank6 only for suitable known hardware. Settings that alter the emulated machine reset it.
- **High Score Cartridge:** attach a legally obtained 4096-byte raw HSC firmware image in File. SRAM is 2048 bytes; save/eject/normal exit preserve it. Under XM, software must enable HSC mapping. Firmware attachment is session-specific. Back up existing score files before replacing them. No firmware is supplied.
- **Input and capture:** see the [desktop user guide](DESKTOP_USER_GUIDE.md) for complete menu, controller, shortcut, capture and storage details.

## Project layout

| Path | Purpose |
|---|---|
| `src/core/` | Portable emulator systems, cartridge and ZIP loading |
| `src/frontend/`, `src/main.cpp` | SDL2 desktop and legacy X11 host applications |
| `include/cipher7800/core_api.h` | Public C ABI v1.16 (62 exports) |
| `Makefile`, `build*.sh` | Incremental targets and clean-build workflows |
| `Cipher7800.workspace`, `Cipher7800_Core.cbp`, `Cipher7800_Frontend.cbp` | Separate Code::Blocks core/frontend projects |
| `tests/`, `tools/` | Active regression suites, diagnostic utilities and GUI harnesses |
| `docs/` | Build, desktop, API, accuracy and release documentation |
| `assets/` | Emulator emblem and icon variants |

**Code::Blocks:** open `Cipher7800.workspace`. Both projects delegate builds to the Makefile. Use the developer script for the full test workflow.

## Accuracy warning

This experimental implementation is not cycle-accurate or certified for full gameplay. See the [system completeness and accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) and [v0.3 release notes](RELEASE_NOTES_v0.3.md). The complete [v0.2 ROM compatibility assessment](ROM_COMPATIBILITY.md) and [CSV inventory](ROM_COMPATIBILITY.csv) document all 1,674 tested ROMs in both boot modes. Supply your own lawfully obtained ROM and firmware files.
