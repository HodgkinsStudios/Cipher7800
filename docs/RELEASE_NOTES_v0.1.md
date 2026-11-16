# Cipher7800 v0.1 — Draft GitHub release notes

**Status:** prepared for an experimental source release; **not yet published, tagged or distributed through GitHub**.

Cipher7800 v0.1 is an early preview of HodgkinsStudios' Atari 7800 emulator written in C++17. It includes a Linux/X11 application and a separate shared emulation core (`libCipher7800Core.so.1`, C ABI v1.9).

## Highlights

- `.a78`, `.bin` and `.rom` cartridge loading, plus direct `.zip` loading (Store/Deflate with CRC validation and limits).
- X11 menu-driven frontend with configurable input, optional SDL2 gamepad support, optional sound and user-provided BIOS handling.
- Selected SALLY CPU, MARIA, RIOT, TIA, POKEY and cartridge mapping capabilities, with significant emulation gaps.
- Separate emulator-only and developer/test build scripts, Code::Blocks workspace and C API.
- 48 synthetic regression suites, two GUI smoke checks and documentation that describes accuracy limits.

## Requirements

Linux/X11 or XWayland, a C++17 toolchain, Xlib development headers, zlib and minizip. Optional native dialog picker (`zenity` or `kdialog`) and SDL2 controller runtime. See the [build guide](BUILD_AND_USAGE.md).

## Build

```bash
sudo apt update
sudo apt install build-essential libx11-dev libminizip-dev zlib1g-dev
./build_emulator.sh
./bin/Cipher7800
```

No copyrighted ROM or BIOS image is included. Supply your own compatible game images; a BIOS can be loaded through the File menu.

## Verification and scope

The locally prepared source passes **48/48 synthetic regression suites**, both existing X11 GUI smoke tests and a check for **41 public C API exports**. These tests confirm only their tested scenarios. No independent broad hardware accuracy assessment or gameplay certification has been completed; **0 games are certified fully playable**.

## Important known limitations

- MARIA DLI/NMI timing and SALLY/MARIA bus arbitration are approximate.
- Robotron: 2084 historical rendering remains incomplete; root cause unconfirmed.
- Cartridge expansion coverage is limited; ZIP decoding does not guarantee board compatibility.
- TIA/POKEY audio, PAL/NTSC display behavior and several controller types are partial or unverified.
- Native macOS/Windows builds, packaged binaries and real-device compatibility guarantees are not supplied.

For evidence, see the [system accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md). Please do not advertise this preview as cycle-accurate or generally compatible with commercial titles.

## Before publication

Confirm the intended software license, test a real Ubuntu installation with a physical controller and native chooser, review trademark/branding rights, and decide whether to publish the experimental preview without gameplay certification. No GitHub release/tag has been created by this preparation work.
