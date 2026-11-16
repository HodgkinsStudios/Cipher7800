#ifndef CIPHER7800_CORE_API_H
#define CIPHER7800_CORE_API_H
/* Stable, C-callable ABI for libCipher7800Core.so. No C++ STL, X11, SDL, or OS types.
 * Library built for Linux x86-64; the core SOURCES use portable C++17.
 * ABI version: 1.9 (compatible major 1); major in upper 16 bits, minor in lower 16 bits.
 */
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32)
#  if defined(CIPHER7800_CORE_BUILD)
#    define CIPHER7800_API __declspec(dllexport)
#  else
#    define CIPHER7800_API __declspec(dllimport)
#  endif
#elif defined(__GNUC__)
#  define CIPHER7800_API __attribute__((visibility("default")))
#else
#  define CIPHER7800_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Cipher7800Core Cipher7800Core;
typedef struct Cipher7800CpuState {
    uint32_t struct_size;
    uint16_t pc;
    uint8_t a,x,y,sp,status;
    uint8_t halted,illegal_opcode;
    uint64_t cycles;
} Cipher7800CpuState;
/* CP05 optional debug/diagnostic counters, not frame-accuracy certification.
 * Values are cumulative from the most recent core hardware reset.
 */
typedef struct Cipher7800MariaStats {
    uint32_t struct_size;
    uint64_t maria_dma_clocks;
    uint64_t zones_loaded;
    uint64_t dli_signals;
    uint64_t clipped_graphics_bytes;
} Cipher7800MariaStats;
/* CP06 read-only per-row MARIA trace. Row is 0..239, corresponding to
 * displayed rasters 16..255 (NTSC) or 41..280 (PAL).
 * Counters reflect the previous step_frame.
 * No SDL/X11/filesystem dependency and no emulator state mutation.
 */
/* CP08: last completed frame timing/interrupt accounting. All fields report
 * *approximate raster-scheduler* events, not CPU/MARIA phi2 pin-level traces.
 * Observation is side-effect free; no ROM/BIOs path needed.
 */
typedef struct Cipher7800FrameTiming {
    uint32_t struct_size;
    uint32_t rasters;
    uint64_t frame_number;
    uint64_t cpu_cycles;
    uint64_t cpu_steps;
    uint64_t cpu_available_slots;
    uint64_t maria_stolen_slots;
    uint64_t wsync_stalls;
    uint64_t dli_requests;
    uint64_t riot_irq_entries;
} Cipher7800FrameTiming;
CIPHER7800_API int cipher7800_frame_timing(const Cipher7800Core* ctx,Cipher7800FrameTiming* out);
typedef struct Cipher7800MariaLineTrace {
    uint32_t struct_size;
    uint16_t raster;
    uint16_t display_list;
    uint16_t character_map;
    uint16_t headers;
    uint16_t direct_bytes;
    uint16_t character_map_reads;
    uint16_t character_graphics_reads;
    uint16_t occupied_pixels;
    uint8_t zone_offset;
    uint8_t zone_flags;
    uint8_t ctrl;
    uint8_t dma_enabled;
    uint32_t dma_clocks;
} Cipher7800MariaLineTrace;
/* CP09 optional MARIA per-row diagnostic extension (ABI 1.7).
 * Preserves the 1.6 trace structure and behavior; diagnostic information is
 * from the most recent completed frame only. No private ROM data is emitted.
 * stop_reason: 0 no DMA, 1 null header, 2 DMA budget, 3 96-header guard.
 */
typedef struct Cipher7800MariaLineDetail {
    uint32_t struct_size;
    uint16_t raster;
    uint16_t dll_entry_address;
    uint16_t display_list_start;
    uint16_t display_list_end;
    uint16_t zero_graphics_bytes;
    uint16_t nonzero_graphics_bytes;
    uint16_t hole_graphics_bytes;
    uint8_t new_zone;
    uint8_t stop_reason;
    uint8_t zone_flags;
    uint8_t ctrl;
} Cipher7800MariaLineDetail;
CIPHER7800_API int cipher7800_maria_line_detail(const Cipher7800Core* ctx,unsigned row,Cipher7800MariaLineDetail* out);
CIPHER7800_API uint32_t cipher7800_api_version(void);
CIPHER7800_API int cipher7800_maria_line_trace(const Cipher7800Core* ctx,unsigned row,Cipher7800MariaLineTrace* out);
CIPHER7800_API unsigned cipher7800_official_opcode_count(void);
CIPHER7800_API Cipher7800Core* cipher7800_create(void);
CIPHER7800_API void cipher7800_destroy(Cipher7800Core* ctx);
/* 1 = success, 0 = failure. Error returned by cipher7800_last_error. */
CIPHER7800_API int cipher7800_load_rom(Cipher7800Core* ctx,const char* utf8_path);
CIPHER7800_API int cipher7800_load_rom_bytes(Cipher7800Core* ctx,const uint8_t* data,size_t length,const char* label);
CIPHER7800_API int cipher7800_load_bios(Cipher7800Core* ctx,const char* utf8_path);
CIPHER7800_API int cipher7800_load_bios_bytes(Cipher7800Core* ctx,const uint8_t* data,size_t length);
CIPHER7800_API int cipher7800_load_saved_bios(Cipher7800Core* ctx);
CIPHER7800_API const char* cipher7800_last_error(const Cipher7800Core* ctx);
CIPHER7800_API void cipher7800_reset(Cipher7800Core* ctx);
CIPHER7800_API void cipher7800_pause(Cipher7800Core* ctx,int paused);
CIPHER7800_API int cipher7800_is_paused(const Cipher7800Core* ctx);
CIPHER7800_API int cipher7800_rom_loaded(const Cipher7800Core* ctx);
CIPHER7800_API int cipher7800_bios_available(const Cipher7800Core* ctx);
/* CP14 optional BIOS bypass: selecting 0 resets the console directly into ROM.
 * Stored BIOS image is kept and can be re-enabled; setting survives reset/load.
 * This helps test PAL cartridges without feeding them an NTSC BIOS.
 */
CIPHER7800_API void cipher7800_set_bios_enabled(Cipher7800Core* ctx,int enabled);
CIPHER7800_API int cipher7800_bios_enabled(const Cipher7800Core* ctx);
/* ABI 1.9: opt-in SuperGame fixed penultimate ROM bank at $4000-$7FFF
 * for ambiguous legacy A78 cartridge headers. OFF by default; no game hacks.
 * This affects only standard SuperGame without an existing $4000 option.
 * Changing it performs a full console reset; selection persists on ROM load.
 */
CIPHER7800_API void cipher7800_set_fixed_bank6_override(Cipher7800Core* ctx,int enabled);
CIPHER7800_API int cipher7800_fixed_bank6_override(const Cipher7800Core* ctx);
CIPHER7800_API int cipher7800_running(const Cipher7800Core* ctx);
CIPHER7800_API int cipher7800_mapper_supported(const Cipher7800Core* ctx);
CIPHER7800_API void cipher7800_set_inputs(Cipher7800Core* ctx,uint16_t pressed_actions);
CIPHER7800_API void cipher7800_step_frame(Cipher7800Core* ctx);
/* Returns consumed CPU cycles. Zero means unsupported opcode, halted, or missing ROM. */
CIPHER7800_API unsigned cipher7800_step_instruction(Cipher7800Core* ctx);
CIPHER7800_API uint64_t cipher7800_frame_count(const Cipher7800Core* ctx);
CIPHER7800_API int cipher7800_cpu_state(const Cipher7800Core* ctx,Cipher7800CpuState* state);
CIPHER7800_API int cipher7800_maria_stats(const Cipher7800Core* ctx,Cipher7800MariaStats* stats);
CIPHER7800_API uint8_t cipher7800_debug_read(Cipher7800Core* ctx,uint16_t address);
CIPHER7800_API void cipher7800_debug_write(Cipher7800Core* ctx,uint16_t address,uint8_t value);
CIPHER7800_API void cipher7800_rom_title(const Cipher7800Core* ctx,char* out,size_t capacity);
/* CP05 buffered MARIA framebuffer: 320x240 ARGB, color timing not hardware-accurate. */
CIPHER7800_API unsigned cipher7800_frame_width(void);
CIPHER7800_API unsigned cipher7800_frame_height(void);
CIPHER7800_API int cipher7800_copy_frame_argb(const Cipher7800Core* ctx,uint32_t* out,size_t pixel_capacity);
/* CP04: nonblocking signed mono PCM interface, independent of any host audio API.
 * Audio samples are produced by step_frame/step_instruction; queue is bounded.
 * Returned sample count is never greater than capacity.
 */
CIPHER7800_API unsigned cipher7800_video_nominal_fps(const Cipher7800Core* ctx);
CIPHER7800_API unsigned cipher7800_audio_rate(const Cipher7800Core* ctx);
CIPHER7800_API size_t cipher7800_audio_available(const Cipher7800Core* ctx);
CIPHER7800_API size_t cipher7800_audio_read_s16(Cipher7800Core* ctx,int16_t* out,size_t capacity);
CIPHER7800_API void cipher7800_audio_mute(Cipher7800Core* ctx,int mute);
#ifdef __cplusplus
}
#endif
#endif
