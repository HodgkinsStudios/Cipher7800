# Cipher7800 — Core API

[Documentation index](README.md) · [Project README](../README.md)

**Library:** `libCipher7800Core.so.1` · **API version:** v1.16 (`0x00010010`) · **Exported functions:** 62 · **Implementation:** C++17 with a C-callable interface.

The shared core is kept separate from the Linux SDL2 desktop and legacy X11 frontend and does not directly depend on Xlib, SDL2 or the graphical shell. The canonical declarations and ABI-level structures are in [`include/cipher7800/core_api.h`](../include/cipher7800/core_api.h); refer to that header when compiling clients.

> This is an **experimental** emulator API. A stable *major* ABI and passing smoke checks do not guarantee hardware fidelity, multithreaded safety, or portability of a compiled Linux `.so` binary to other platforms.

## Building and linking

Compile the library using `make core` or the whole application with `./build_emulator.sh`. The resulting files are:

```text
lib/libCipher7800Core.so.1.0.0   Versioned implementation
lib/libCipher7800Core.so.1       ELF SONAME symlink
lib/libCipher7800Core.so         Development linker symlink
```

In a C or C++ client, include `cipher7800/core_api.h` and link using `-Llib -lCipher7800Core`. The runtime loader must be able to find the `.so.1` SONAME; the supplied executable uses an ELF RUNPATH relative to itself.

```c
#include <cipher7800/core_api.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    if ((cipher7800_api_version() >> 16) != 1) return 2;
    Cipher7800Core *core = cipher7800_create();
    if (!core) return 1;

    if (!cipher7800_load_rom(core, "/path/to/your/game.a78")) {
        fprintf(stderr, "Load failed: %s\n", cipher7800_last_error(core));
        cipher7800_destroy(core);
        return 3;
    }

    cipher7800_set_inputs(core, 0);  /* no controls pressed */
    cipher7800_step_frame(core);
    printf("Frame: %llu\n", (unsigned long long)cipher7800_frame_count(core));
    cipher7800_destroy(core);
    return 0;
}
```

**ROM container note:** `cipher7800_load_rom()` accepts supported file paths including ZIP Store/Deflate archives. `cipher7800_load_rom_bytes()` accepts raw ROM byte data through the existing bytes API; do not assume ZIP decoding by the bytes API without checking its implementation. A successful load does not establish gameplay compatibility.

## API groups

| Capability | Public functions |
| --- | --- |
| Version and lifecycle | `cipher7800_api_version`, `cipher7800_create`, `cipher7800_destroy` |
| ROM/BIOS and errors | `cipher7800_load_rom`, `cipher7800_load_rom_bytes`, `cipher7800_load_bios`, `cipher7800_load_bios_bytes`, `cipher7800_load_saved_bios`, `cipher7800_last_error`, `cipher7800_rom_title` |
| Reset/pause/status | `cipher7800_reset`, `cipher7800_pause`, `cipher7800_is_paused`, `cipher7800_rom_loaded`, `cipher7800_running`, `cipher7800_bios_available`, `cipher7800_mapper_supported` |
| BIOS and special board settings | `cipher7800_set_bios_enabled`, `cipher7800_bios_enabled`, `cipher7800_set_fixed_bank6_override`, `cipher7800_fixed_bank6_override`, `cipher7800_set_bank6_policy`, `cipher7800_bank6_policy`, `cipher7800_set_region_policy`, `cipher7800_region_policy` |
| Expansion selection | `cipher7800_set_expansion_policy`, `cipher7800_expansion_policy`, `cipher7800_expansion_type` |
| Optional HSC | `cipher7800_load_hsc`, `cipher7800_load_hsc_bytes`, `cipher7800_unload_hsc`, `cipher7800_hsc_available`, `cipher7800_hsc_import_nvram`, `cipher7800_hsc_export_nvram`, `cipher7800_hsc_load_nvram`, `cipher7800_hsc_save_nvram` |
| Input and execution | `cipher7800_set_inputs`, `cipher7800_set_difficulty_switches`, `cipher7800_difficulty_switches`, `cipher7800_step_frame`, `cipher7800_step_instruction`, `cipher7800_frame_count`, `cipher7800_official_opcode_count` |
| Optional light gun | `cipher7800_set_lightgun`, `cipher7800_lightgun_connected` |
| Optional paddles | `cipher7800_set_paddles`, `cipher7800_paddles_connected` |
| Video | `cipher7800_frame_width`, `cipher7800_frame_height`, `cipher7800_copy_frame_argb`, `cipher7800_video_nominal_fps` |
| Audio | `cipher7800_audio_rate`, `cipher7800_audio_available`, `cipher7800_audio_read_s16`, `cipher7800_audio_mute` |
| CPU/memory diagnostics | `cipher7800_cpu_state`, `cipher7800_debug_read`, `cipher7800_debug_write` |
| MARIA and timing diagnostics | `cipher7800_maria_stats`, `cipher7800_maria_line_trace`, `cipher7800_maria_line_detail`, `cipher7800_frame_timing` |

All functions above are prefixed `cipher7800_` in the header. The compiled symbol audit verifies **62 public exports** through `make check-abi`.

## Usage contracts and caveats

### Handle and ABI version

`Cipher7800Core` is opaque. Allocate with `cipher7800_create()` and release with `cipher7800_destroy()`. Keep one owning emulation thread per instance; the project currently makes **no thread-safety or reentrancy guarantee**. Avoid concurrent calls from audio callbacks or UI threads unless separately synchronized.

The returned API version encodes `major << 16 | minor`. Compatible major 1 clients should still check minor versions before using functions introduced after the version they were compiled against. The v1.14 API adds eight HSC functions and retains all 49 v1.13 symbols; do not blindly call functions that an older runtime might lack.

### Optional light gun (ABI 1.12)

`cipher7800_set_lightgun(ctx, port, connected, x, y, trigger)` opts port 0 or 1 into a light-gun controller. Aim coordinates are native framebuffer pixels; negative or out-of-range coordinates are offscreen. Trigger is boolean. `cipher7800_lightgun_connected` reports the selected port's state. Disconnect to restore standard joystick operation. The desktop Input menu selects the controller type per port. The beam/brightness sensor is a digital approximation, not a calibrated optical model. No automatic controller switching based on ROM names is performed.

### Optional paddles (ABI 1.16)

`cipher7800_set_paddles(ctx, port, connected, first, second, fire_first, fire_second)` attaches two paddles to port 0 or 1. Positions are unsigned 16-bit resistance settings (0 = minimum, 65535 = maximum); fire flags are boolean. The paddles are independent, and connecting paddles disconnects that port's light gun. Connecting a light gun likewise disconnects its paddles. Detaching restores joystick input. The controller type and resistance persist across reset, while the fire buttons and capacitor charges reset. The desktop controller selector cycles joystick, light gun, and mouse paddles (X/Y axes, left/right mouse buttons). The RC model uses deterministic charge accumulation from emulated clock time; it is not an electrically calibrated simulation. No ROM-specific controller switching.

### ROM and BIOS

The file-path API uses UTF-8 paths. The load functions return 1 on success and 0 on failure; use `cipher7800_last_error()` to inspect the instance-specific message after failure. BIOS images must be supplied by the user and are not part of this repository. The BIOS-enable flag allows direct cartridge reset-vector startup when disabled, without discarding a previously loaded BIOS.

`cipher7800_set_bank6_policy(ctx, mode)` selects 0 (header only), 1 (forced fixed Bank6 for otherwise ambiguous compatible SuperGame boards), or 2 (legacy auto, default). Legacy auto uses ROM geometry, vector layout and explicit POKEY register-write patterns to resolve selected ambiguous v1/v2 headers. These are heuristics, not proof of the physical PCB; select header-only for strict board testing. The previous boolean API selects 0 or 1 explicitly and its getter reports mode 1 only. A policy change resets the loaded console. Explicit modern board metadata is preserved.

`cipher7800_set_region_policy(ctx, mode)` selects Auto (0, cartridge metadata), NTSC (1), or PAL (2). Invalid values are ignored. A change resets the console; the policy persists across ROM loads and resets for that core instance. It controls raster timing, viewport and audio clock and selects the matching stored regional BIOS when available; it does not bypass authentication. `cipher7800_region_policy` returns the selected policy.

Persistent BIOS imports distinguish 4 KiB NTSC and 16 KiB PAL images by size. When both are installed the selected region determines which firmware is mapped; a single installed image can serve as fallback. Raw-memory BIOS loads explicitly override the stored selection until a file import or saved-BIOS reload. The PAL BIOS can execute its embedded game with no cartridge when PAL is selected.

### Optional High Score Cartridge (ABI 1.14)

Supply an exact 4096-byte raw firmware image with `cipher7800_load_hsc` or `cipher7800_load_hsc_bytes`. The standalone HSC is detached by default. Successful attachment/replacement and detachment reset the console, without erasing the 2048-byte SRAM. The original firmware executes as CPU code; no firmware or score routines are synthesized. In native 7800 mode, the firmware is mapped read-only at `$3000–$3FFF`, and persistent RAM at `$1000–$17FF`, visible to CPU and MARIA. HSC is not mapped in the partial 2600 mode. HSC takes precedence over other mappings in these windows when attached; conflicting expansion combinations are unverified.

`cipher7800_hsc_import_nvram` / `cipher7800_hsc_export_nvram` accept exactly 2048 raw bytes; corresponding load/save functions use exact-length binary files. SRAM exists per handle even while detached; initial contents are zero, and it survives reset and cartridge change. Invalid input lengths or file reads do not change the existing ROM or SRAM. Save replaces the file through a temporary sibling file; explicit save is required for core-only clients before destroy. Functions returning `int` use 1 success, 0 failure. No automatic firmware selection, full XM support, real firmware execution certification, or analog battery/decay behavior is claimed.

### Input

`cipher7800_set_inputs(ctx, uint16_t pressed_actions)` accepts the following bit assignments:

| Bits | Actions |
| --- | --- |
| 0–5 | Player 1: Up, Down, Left, Right, Fire 1, Fire 2 |
| 6–11 | Player 2: Up, Down, Left, Right, Fire 1, Fire 2 |
| 12–14 | Console: Select, Reset, Pause |

The separate difficulty-switch mask uses bit 0 for player 1 Advanced and bit 1 for player 2 Advanced (clear = Basic). The default is 3; positions persist across reset and ROM loading for the lifetime of the handle. RIOT port B DDR still determines whether these external levels are visible. The frontend is responsible for keyboard/gamepad mapping. These are action-mask inputs, not a device API.

### Frames, audio and diagnostics

The provisional MARIA output is **320 × 240**, read with `cipher7800_copy_frame_argb()` as row-major `uint32_t` ARGB pixels. `cipher7800_video_nominal_fps()` reports the current nominal region rate. Frame generation and scheduling are approximate; do not interpret the nominal rate as real measured speed.

Audio is a bounded queue of signed **16-bit mono** PCM samples. `cipher7800_audio_rate()` currently reports **48,000 Hz**. A client polls `cipher7800_audio_available()` and reads at most its supplied buffer capacity with `cipher7800_audio_read_s16()`. Current TIA/POKEY sound is approximate, not calibrated waveform emulation.

Diagnostic records (`Cipher7800CpuState`, `Cipher7800MariaStats`, `Cipher7800MariaLineTrace`, `Cipher7800MariaLineDetail`, `Cipher7800FrameTiming`) require callers to initialize the `struct_size` field to `sizeof(the_struct)` before reading. MARIA trace rows cover the **last completed frame**, with an output-row range of 0–239. The timing fields record **the emulator's estimated scheduler**, not real bus-level hardware traces.

`cipher7800_debug_read()` and `cipher7800_debug_write()` are diagnostic accessors and may interact with emulated hardware state; do not assume they are observational or side-effect free. `step_instruction()` returns zero when halted, unsupported, or missing a ROM.

## Architecture and compatibility rules

- Keep X11, host audio, SDL2, native file dialogs and platform UI code outside `src/core/`.
- Frontends must use the public C API; the provided desktop and X11 applications use `CoreClient` rather than including private emulator internals.
- Preserve ABI major 1, exported C entry points and public structure prefixes, or explicitly bump the major with migration documentation.
- Validate changes with `make test`, `make check-abi` and the three legacy X11 GUI smoke tests and `make gui-desktop-smoke`.
- A Linux shared library is **not** a cross-platform binary; no Windows/macOS frontend or ABI build is claimed for v0.3.

For accuracy limitations and the distinction between static implementation review and real-hardware verification, see [System completeness and accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

### Expansion selection (v1.15)
`cipher7800_set_expansion_policy(core, mode)`: 0 Auto (A78 XM passthrough bit), 1 None, 2 XBoard, 3 later XM. Changes reset the console; invalid modes are ignored. `cipher7800_expansion_policy` returns selection; `cipher7800_expansion_type` returns resolved 1/2/3 (0 for null context). The XM model requires user-supplied HSC firmware for its score service; no firmware is bundled. Native XM register mapping and RAM/audio support are partial reference models, not a physical board certification.

### Partial SOUPER memory mapping

`cipher7800_mapper_supported` indicates implemented address mapping, not audio completeness or verified gameplay. An explicitly declared, exact 512 KiB original SOUPER memory-only image (legacy type 0x1000 or v4 mapper 4, zero options/audio/interrupts) now has CPU/MARIA views and 32 KiB paged RAM. BupChip/streaming audio, flash variants and undeclared mapper combinations are not implemented. The internal cartridge warning records these limitations; the existing public ABI does not expose a warning string. The included mapper regression fixtures are synthetic.
