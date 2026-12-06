# Cipher7800 v0.2 — Desktop user guide

The v0.2 desktop frontend is derived from the maintainer-provided CipherSMS interface. The Atari 7800 emulation core remains separate from the desktop. The SDL2 desktop is now the default; run `./bin/Cipher7800 --legacy-x11` for the previous X11 application.

## Start

On Ubuntu 24.04 install `libsdl2-2.0-0 libgtk-3-0t64 libx11-6 libminizip1 zlib1g libstdc++6` (use `libgtk-3-0` on older distributions). From source, install `build-essential libx11-dev libminizip-dev zlib1g-dev` and run `./build_emulator.sh`. Launch `./bin/Cipher7800` or pass a ROM path as the first argument. Open a ROM or ZIP in File > Load ROM, or drop a file on the main window. No games, BIOS or HSC firmware are distributed.

The desktop uses the same pixel text, dark panels, blue borders, nine-menu structure and controller layout as CipherSMS. It starts windowed at 1100 × 720; resize as needed. The game uses nearest-neighbor aspect-preserving display unless stretched mode is selected. ESC cycles windowed, aspect-preserving fullscreen and stretched fullscreen. F11 toggles between windowed and aspect-preserving fullscreen (from either fullscreen mode it returns to windowed). Menus hide in fullscreen gameplay. ESC during replay reconstruction cancels the operation. Opening menus or configuration panels suspends emulation and clears the host audio queue.

## Menus

| Menu | Actions |
|---|---|
| File | ROM/ZIP, reset, import real NTSC/PAL BIOS, bypass toggle, HSC attach/eject/save, quit |
| Input | Port 1/2 connect, device type (joystick/light gun/paddles) |
| Configure | Controller mapping panel, Atari hardware panel (region, expansion, Bank6, difficulty), display mode, 100/50/25% speed |
| System | Pause, five replay-state slots, save/load |
| Record | Native 320×240 PNG, raw AVI + mono PCM, stop, record toast/timer, custom/default output folder |
| Audio | Global host mute |
| TAS | Record digital input from reset, finish movie, open/play movie, stop replay |
| Cheats | Add/edit/remove/toggle bounded native RAM byte writes, global enable |
| Help | Atari-specific About panel |

## Default bindings

| Action | Key |
|---|---|
| Port 1 directions / fire 1 / fire 2 | Arrows / Z / X |
| Port 2 directions / fire 1 / fire 2 | WASD / F / G |
| Console Select / Reset / Pause | F1 / F2 / P |
| Save / load replay state / next slot | F5 / F8 / F6 |
| Screenshot / record / stop recording | F9 / F10 / F12 |
| Rewind one second (60 frames; PAL 1.2 s) | R |
| Hold fast-forward | T (150%) |

Controller Input allows keyboard, SDL standardized gamepad and joystick button/axis/hat mapping, reset defaults, clear binding, save and return. Choose automatic, keyboard-only or explicit connected pad assignment per port. Physical controllers, mouse peripherals and live audio require manual testing. Some prior input.cfg mappings migrate on first run, but the new configuration uses a separate file; the legacy file is not deleted.

## Storage

Data lives under `${XDG_DATA_HOME:-$HOME/.local/share}/HodgkinsStudios/Cipher7800`:

- `config/desktop.ini`: desktop settings and bindings.
- `bios/atari7800_ntsc.rom`, `bios/atari7800_pal.rom` and legacy fallback `bios/atari7800_bios.rom`: core firmware storage; import the 4 KiB NTSC and 16 KiB PAL images separately.
- `hsc/scores.bin`: original HSC persistence location. HSC ROM attachment is session-specific; reattach your own image when needed. Eject/save/normal exit preserve SRAM.
- `Screenshots/`, `Videos/`: PNG and AVI output. AVI output folder can be changed in Record. AVI uses uncompressed video and 48 kHz PCM, so files grow quickly; recording stops at its size/I/O limit.
- `SaveState/`: five per-ROM `.rpl` slots; `TAS/`: `.tas` input movies; `Cheats/`: per-ROM RAM cheat lists.

## Replay states, rewind, and TAS — intentional limitations

The core exposes no arbitrary memory snapshot/restore ABI. The desktop does **not** pretend to serialize the core. Instead, it records frame input masks from a fresh start and reconstructs a candidate core using the original ROM and same hardware/BIOS configuration. CPU state, frame count, framebuffer and accumulated PCM fingerprint are checked before replacing the live core. This is a bounded replay mechanism, not a proof of complete internal state equivalence. Corrupt files or mismatched settings are refused. CRC32 is an identity/integrity check, not a cryptographic authentication mechanism.

Replay slots and TAS require digital controllers, no attached HSC, no enabled cheats, an unchanged ROM file and an uninterrupted journal from reset. Max 36,000 frames (about ten minutes NTSC, twelve minutes PAL). Changes to hardware, peripherals, BIOS or cheats invalidate the current journal; start a new session/reset. Long replay loads may take time; ESC cancels. Use the R shortcut (or its remapped binding) to rewind; there is no rewind menu entry. Rewind reconstructs the state 60 frames earlier, not continuous instantaneous reverse playback. TAS records from reset and replays input frames at normal speed; this is not a frame editor, and files are not compatible with CipherSMS. HSC/analog/cheat sessions are intentionally excluded to avoid false state restoration.

RAM cheats accept `AAAA:VV` hex byte writes at `$1800–$27FF`, only with BIOS bypass and a native supported cartridge. No SMS-specific Game Genie/Pro Action Replay decoder or cartridge patching. Disable cheats before recording/replay.

The existing core exposes one mixed PCM stream. Host global mute is supported, but per-chip/per-channel audio masking and instantaneous arbitrary state snapshots are deferred until explicit core interfaces can be implemented and verified. These frontend features do not require new core API exports.

## Testing and fallback

`make gui-desktop-smoke` exercises the new frontend in Xvfb, with synthetic media only. `make gui-smoke gui-zip-smoke gui-hsc-smoke` exercise legacy X11; `make test` runs the 99 existing core suites and `make check-abi` checks the existing 62 exports. The optional native GTK/XTest smoke is `xvfb-run -a python3 tools/desktop_native_smoke.py` (requires Python Xlib). Real controller hot-plug, desktop environment differences and audible sound quality still require manual testing. See the [ROM compatibility assessment](ROM_COMPATIBILITY.md) for the complete v0.2 initial sweep (1,674 files, 3,348 configurations).
