# Cipher7800 — Public C API Reference

**Library:** `libCipher7800Core.so.1` · **API version:** v1.9 (`0x00010009`) · **Exported functions:** 41 · **Implementation:** C++17 with a C-callable interface.

The shared core is kept separate from the native Linux/X11 frontend and does not directly depend on Xlib, SDL2 or the graphical shell. The canonical declarations and ABI-level structures are in [`include/cipher7800/core_api.h`](../include/cipher7800/core_api.h); refer to that header when compiling clients.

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
| BIOS and special board settings | `cipher7800_set_bios_enabled`, `cipher7800_bios_enabled`, `cipher7800_set_fixed_bank6_override`, `cipher7800_fixed_bank6_override` |
| Input and execution | `cipher7800_set_inputs`, `cipher7800_step_frame`, `cipher7800_step_instruction`, `cipher7800_frame_count`, `cipher7800_official_opcode_count` |
| Video | `cipher7800_frame_width`, `cipher7800_frame_height`, `cipher7800_copy_frame_argb`, `cipher7800_video_nominal_fps` |
| Audio | `cipher7800_audio_rate`, `cipher7800_audio_available`, `cipher7800_audio_read_s16`, `cipher7800_audio_mute` |
| CPU/memory diagnostics | `cipher7800_cpu_state`, `cipher7800_debug_read`, `cipher7800_debug_write` |
| MARIA and timing diagnostics | `cipher7800_maria_stats`, `cipher7800_maria_line_trace`, `cipher7800_maria_line_detail`, `cipher7800_frame_timing` |

All functions above are prefixed `cipher7800_` in the header. The compiled symbol audit verifies **41 public exports** through `make check-abi`.

## Usage contracts and caveats

### Handle and ABI version

`Cipher7800Core` is opaque. Allocate with `cipher7800_create()` and release with `cipher7800_destroy()`. Keep one owning emulation thread per instance; the project currently makes **no thread-safety or reentrancy guarantee**. Avoid concurrent calls from audio callbacks or UI threads unless separately synchronized.

The returned API version encodes `major << 16 | minor`. Compatible major 1 clients should still check minor versions before using functions introduced after the version they were compiled against. The v1.9 API is additive relative to previous v1.x declarations; do not blindly call functions that an older runtime might lack.

### ROM and BIOS

The file-path API uses UTF-8 paths. The load functions return 1 on success and 0 on failure; use `cipher7800_last_error()` to inspect the instance-specific message after failure. BIOS images must be supplied by the user and are not part of this repository. The BIOS-enable flag allows direct cartridge reset-vector startup when disabled, without discarding a previously loaded BIOS.

The opt-in fixed Bank6 override applies to a narrow class of ambiguous SuperGame cartridge headers; it is **off by default** and is not a general-purpose board detection fix.

### Input

`cipher7800_set_inputs(ctx, uint16_t pressed_actions)` accepts the following bit assignments:

| Bits | Actions |
| --- | --- |
| 0–5 | Player 1: Up, Down, Left, Right, Fire 1, Fire 2 |
| 6–11 | Player 2: Up, Down, Left, Right, Fire 1, Fire 2 |
| 12–14 | Console: Select, Reset, Pause |

The frontend is responsible for keyboard/gamepad mapping. These are action-mask inputs, not a device API.

### Frames, audio and diagnostics

The provisional MARIA output is **320 × 240**, read with `cipher7800_copy_frame_argb()` as row-major `uint32_t` ARGB pixels. `cipher7800_video_nominal_fps()` reports the current nominal region rate. Frame generation and scheduling are approximate; do not interpret the nominal rate as real measured speed.

Audio is a bounded queue of signed **16-bit mono** PCM samples. `cipher7800_audio_rate()` currently reports **48,000 Hz**. A client polls `cipher7800_audio_available()` and reads at most its supplied buffer capacity with `cipher7800_audio_read_s16()`. Current TIA/POKEY sound is approximate, not calibrated waveform emulation.

Diagnostic records (`Cipher7800CpuState`, `Cipher7800MariaStats`, `Cipher7800MariaLineTrace`, `Cipher7800MariaLineDetail`, `Cipher7800FrameTiming`) require callers to initialize the `struct_size` field to `sizeof(the_struct)` before reading. MARIA trace rows cover the **last completed frame**, with an output-row range of 0–239. The timing fields record **the emulator's estimated scheduler**, not real bus-level hardware traces.

`cipher7800_debug_read()` and `cipher7800_debug_write()` are diagnostic accessors and may interact with emulated hardware state; do not assume they are observational or side-effect free. `step_instruction()` returns zero when halted, unsupported, or missing a ROM.

## Architecture and compatibility rules

- Keep X11, host audio, SDL2, native file dialogs and platform UI code outside `src/core/`.
- Frontends must use the public C API; the provided X11 UI uses `CoreClient` rather than including private emulator internals.
- Preserve ABI major 1, exported C entry points and public structure prefixes, or explicitly bump the major with migration documentation.
- Validate changes with `make test`, `make check-abi` and the two X11 GUI smoke tests.
- A Linux shared library is **not** a cross-platform binary; no Windows/macOS frontend or ABI build is claimed for v0.1.

For accuracy limitations and the distinction between static implementation review and real-hardware verification, see [System completeness and accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).
