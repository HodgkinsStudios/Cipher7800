# Cipher7800 v0.2 - portable shared core and SDL2 desktop / X11 fallback.
CXX ?= g++
CC ?= gcc
CXXFLAGS ?= -std=c++17 -O2 -g -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc -Iinclude
LDLIBS_FRONT = -lX11 -ldl -pthread -lz
CORE_SRC := $(wildcard src/core/*.cpp) $(wildcard src/core/ymfm/src/*.cpp)
CORE_OBJ := $(patsubst src/%.cpp,build/%.o,$(CORE_SRC))
FRONT_SRC := $(wildcard src/frontend/*.cpp) src/main.cpp
FRONT_OBJ := $(patsubst src/%.cpp,build/%.o,$(FRONT_SRC))
LDLIBS_CORE = -lminizip -lz
SHARED = lib/libCipher7800Core.so.1.0.0
RUNPATH = -Wl,-rpath,'$$ORIGIN/../lib'
.PHONY: all emulator dev-tools clean test run gui-smoke gui-zip-smoke gui-hsc-smoke check-abi core frontend
# Normal builds produce ONLY the frontend and its versioned shared core.
all: emulator
emulator: bin/Cipher7800
# Diagnostic tools are opt-in (build.sh), never produced by the emulator-only build.
dev-tools: bin/rom_boot_stage bin/maria_trace_dump bin/frame_timing_dump bin/rom_boot_audit bin/rom_interaction_probe
core: $(SHARED)
frontend: bin/Cipher7800
$(SHARED): $(CORE_OBJ)
	@mkdir -p lib
	$(CXX) -shared -Wl,-soname,libCipher7800Core.so.1 -o $@ $^ $(LDLIBS_CORE)
	ln -sfn libCipher7800Core.so.1.0.0 lib/libCipher7800Core.so.1
	ln -sfn libCipher7800Core.so.1.0.0 lib/libCipher7800Core.so
lib/libCipher7800Core.so: $(SHARED)
	@ln -sfn libCipher7800Core.so.1.0.0 $@
bin/Cipher7800: $(FRONT_OBJ) lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) -o $@ $(FRONT_OBJ) -Llib -lCipher7800Core $(RUNPATH) $(LDLIBS_FRONT)
build/core/ymfm/src/%.o: CXXFLAGS += -Wno-unused-parameter
build/core/%.o: src/core/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -fPIC -fvisibility=hidden -MMD -MP -c $< -o $@
build/frontend/%.o: src/frontend/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@
build/main.o: src/main.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@
bin/core_tests: tests/core_tests.cpp src/frontend/InputConfig.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ tests/core_tests.cpp src/frontend/InputConfig.cpp -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_tests: tests/cpu_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_decimal_tests: tests/cpu_decimal_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/abi_smoke: tests/abi_smoke.c lib/libCipher7800Core.so
	@mkdir -p bin
	$(CC) -Iinclude -std=c11 -O2 -Wall -Wextra -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/bios_file_smoke: tests/bios_file_smoke.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/riot_tests: tests/riot_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/audio_tests: tests/audio_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_extended_tests: tests/maria_extended_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_tests: tests/maria_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_pipeline_tests: tests/maria_pipeline_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/io_waitstate_tests: tests/io_waitstate_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/input_ports_tests: tests/input_ports_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/frame_timing_dump: tools/frame_timing_dump.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/rom_boot_audit: tools/rom_boot_audit.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/rom_interaction_probe: tools/rom_interaction_probe.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_trace_dump: tools/maria_trace_dump.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_write_mode_tests: tests/maria_write_mode_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_character_map_tests: tests/maria_character_map_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/rom_zip_loading_tests: tests/rom_zip_loading_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH) $(LDLIBS_CORE)
bin/rom_frame_smoke: tests/rom_frame_smoke.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_trace: tests/cpu_trace.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/rom_execution_smoke: tests/rom_execution_smoke.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_wrap_tests: tests/maria_wrap_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/riot_clock_tests: tests/riot_clock_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/wsync_frame_tests: tests/wsync_frame_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/riot_pa7_irq_tests: tests/riot_pa7_irq_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_dma_budget_tests: tests/maria_dma_budget_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/frame_timing_tests: tests/frame_timing_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/pokey_4000_mirror_tests: tests/pokey_4000_mirror_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_nop_discarded_read_tests: tests/cpu_nop_discarded_read_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/tia_input_read_alias_tests: tests/tia_input_read_alias_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cartridge_manual_bank6_tests: tests/cartridge_manual_bank6_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cartridge_mapper_variants_tests: tests/cartridge_mapper_variants_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/riot_prescaler_restore_tests: tests/riot_prescaler_restore_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_line_detail_tests: tests/maria_line_detail_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/audio_mode_families_tests: tests/audio_mode_families_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_dma_stop_tests: tests/maria_dma_stop_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_physical_lineram_tests: tests/maria_physical_lineram_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_pal_raster_tests: tests/maria_pal_raster_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/maria_vblank_dpp_tests: tests/maria_vblank_dpp_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_nmos_extended_tests: tests/cpu_nmos_extended_tests.cpp $(CORE_OBJ)
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)
bin/pokey_cart_tests: tests/pokey_cart_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cartridge_activision_absolute_tests: tests/cartridge_activision_absolute_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_nmos_immediate_tests: tests/cpu_nmos_immediate_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_bus_dummy_tests: tests/cpu_bus_dummy_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_irq_pipeline_tests: tests/cpu_irq_pipeline_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/gui_hsc_smoke: tests/gui_hsc_smoke.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -lX11
gui-hsc-smoke: bin/Cipher7800 bin/gui_hsc_smoke
	bash tools/gui_hsc_smoke.sh
bin/gui_zip_smoke: tests/gui_zip_smoke.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -lX11
bin/gui_smoke: tests/gui_smoke.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -lX11
check-abi: $(SHARED) bin/Cipher7800
	@echo '[Core exports]'; nm -D --defined-only $(SHARED) | grep 'cipher7800_' | wc -l
	@echo '[Core deps]'; ldd $(SHARED)
	@echo '[Frontend deps]'; ldd bin/Cipher7800 | grep Cipher7800Core
run: bin/Cipher7800
	./bin/Cipher7800
gui-zip-smoke: bin/Cipher7800 bin/gui_zip_smoke
	bash tools/gui_zip_smoke.sh
gui-smoke: bin/Cipher7800 bin/gui_smoke
	@command -v xvfb-run >/dev/null || { echo 'Install xvfb'; exit 1; }
	xvfb-run -a sh -c './bin/Cipher7800 --legacy-x11 > /tmp/cipher7800_gui_smoke.log 2>&1 & pid=$$!; ./bin/gui_smoke; result=$$?; kill $$pid 2>/dev/null || true; wait $$pid 2>/dev/null || true; exit $$result'
bin/maria_bus_window_tests: tests/maria_bus_window_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/cpu_bus_resume_tests: tests/cpu_bus_resume_tests.cpp $(filter-out src/core/CoreApi.cpp,$(CORE_SRC))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/inptctrl_mode_tests: tests/inptctrl_mode_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/boot_mode_loss_tests: tests/boot_mode_loss_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

test: bin/cartridge_incomplete_geometry_tests bin/boot_mode_loss_tests bin/pokey_serial_input_tests bin/pokey_hpf_delay_tests bin/pokey_noise_phase_tests bin/riot_pin_readback_tests bin/maria_header_boundary_tests bin/pokey_pcm_integration_tests bin/cartridge_souper_tests bin/pokey_reload_timing_tests bin/pokey_serial_reset_tests bin/pokey_twotone_tests bin/pokey_serial_tests bin/pal_bios_no_cart_tests bin/regional_bios_storage_tests bin/lightgun_raster_carry_tests bin/legacy_xm_linear_rom_tests bin/xm_control_lock_tests bin/maria_dma_fetch_boundary_tests bin/maria_frame_boundary_tests bin/tia_audio_circuit_tests bin/cartridge_legacy_layout_tests bin/maria_doublewide_boundary_tests bin/riot_wrap_collision_tests bin/maria_slow_halt_tests bin/tia_mode_decode_tests bin/maria_first_dma_tests bin/paddle_tests bin/covox_tests bin/fm_resampler_tests bin/pokey_irq_wiring_tests bin/expansion_board_tests bin/ym2151_tests bin/high_score_cartridge_tests bin/cpu_nmi_hijack_tests bin/lightgun_tests bin/cpu_irq_poll_tests bin/pokey_output_tests bin/difficulty_switch_tests bin/pokey_timer_phase_tests bin/boot_stage_tests bin/cpu_bus_matrix_tests bin/maria_raster_palette_tests bin/inptctrl_mode_tests bin/maria_bus_window_tests bin/cpu_bus_resume_tests bin/rom_zip_loading_tests bin/pokey_highpass_tests bin/cpu_stack_bus_phase_tests bin/cpu_nop_discarded_read_tests bin/tia_input_read_alias_tests bin/pokey_4000_mirror_tests bin/cartridge_manual_bank6_tests bin/cpu_irq_bus_fetch_tests bin/cpu_las_tests bin/riot_phase_visibility_tests bin/reset_input_defaults_tests bin/bios_bypass_tests bin/cpu_branch_brk_bus_tests bin/pokey_polynomial_tests bin/maria_phase_start_tests bin/cpu_nmos_immediate_tests bin/cpu_bus_dummy_tests bin/cpu_irq_pipeline_tests bin/cartridge_activision_absolute_tests bin/cpu_nmos_extended_tests bin/pokey_cart_tests bin/core_tests bin/cpu_tests bin/cpu_decimal_tests bin/abi_smoke bin/maria_tests bin/riot_tests bin/audio_tests bin/maria_extended_tests bin/maria_pipeline_tests bin/io_waitstate_tests bin/input_ports_tests bin/maria_character_map_tests bin/maria_write_mode_tests bin/maria_wrap_tests bin/riot_clock_tests bin/wsync_frame_tests bin/riot_pa7_irq_tests bin/maria_dma_budget_tests bin/frame_timing_tests bin/cartridge_mapper_variants_tests bin/riot_prescaler_restore_tests bin/maria_line_detail_tests bin/audio_mode_families_tests bin/maria_dma_stop_tests bin/maria_physical_lineram_tests bin/maria_pal_raster_tests bin/maria_vblank_dpp_tests bin/cartridge_bankset_tests bin/maria_dll_latch_tests bin/cpu_arithmetic_matrix_tests bin/pokey_init_irq_tests bin/tia_trigger_latch_tests
	./bin/cartridge_incomplete_geometry_tests
	./bin/boot_mode_loss_tests
	./bin/pokey_serial_input_tests
	./bin/pokey_hpf_delay_tests
	./bin/pokey_noise_phase_tests
	./bin/riot_pin_readback_tests
	./bin/maria_header_boundary_tests
	./bin/pokey_pcm_integration_tests
	./bin/cartridge_souper_tests
	./bin/pokey_reload_timing_tests
	./bin/pokey_serial_reset_tests
	./bin/pokey_twotone_tests
	./bin/pokey_serial_tests
	./bin/pal_bios_no_cart_tests
	./bin/regional_bios_storage_tests
	./bin/lightgun_raster_carry_tests
	./bin/legacy_xm_linear_rom_tests
	./bin/xm_control_lock_tests
	./bin/maria_dma_fetch_boundary_tests
	./bin/maria_frame_boundary_tests
	./bin/tia_audio_circuit_tests
	./bin/cartridge_legacy_layout_tests
	./bin/maria_doublewide_boundary_tests
	./bin/riot_wrap_collision_tests
	./bin/maria_slow_halt_tests
	./bin/tia_mode_decode_tests
	./bin/maria_first_dma_tests
	./bin/lightgun_tests
	./bin/rom_zip_loading_tests
	./bin/pokey_highpass_tests
	./bin/cpu_stack_bus_phase_tests
	./bin/cpu_nop_discarded_read_tests
	./bin/tia_input_read_alias_tests
	./bin/pokey_4000_mirror_tests
	./bin/cartridge_manual_bank6_tests
	./bin/cpu_irq_bus_fetch_tests
	./bin/cpu_las_tests
	./bin/riot_phase_visibility_tests
	./bin/reset_input_defaults_tests
	./bin/bios_bypass_tests
	./bin/cpu_branch_brk_bus_tests
	./bin/pokey_polynomial_tests
	./bin/maria_phase_start_tests
	./bin/cpu_nmos_immediate_tests
	./bin/cpu_bus_dummy_tests
	./bin/cpu_irq_pipeline_tests
	./bin/cartridge_activision_absolute_tests
	./bin/core_tests
	./bin/pokey_cart_tests
	./bin/cpu_nmos_extended_tests
	./bin/cpu_tests
	./bin/cpu_decimal_tests
	./bin/abi_smoke
	./bin/maria_tests
	./bin/riot_tests
	./bin/audio_tests
	./bin/maria_extended_tests
	./bin/maria_pipeline_tests
	./bin/io_waitstate_tests
	./bin/input_ports_tests
	./bin/maria_character_map_tests
	./bin/maria_write_mode_tests
	./bin/maria_wrap_tests
	./bin/riot_clock_tests
	./bin/wsync_frame_tests
	./bin/riot_pa7_irq_tests
	./bin/maria_dma_budget_tests
	./bin/frame_timing_tests
	./bin/cartridge_mapper_variants_tests
	./bin/riot_prescaler_restore_tests
	./bin/maria_line_detail_tests
	./bin/audio_mode_families_tests
	./bin/maria_dma_stop_tests
	./bin/maria_physical_lineram_tests
	./bin/maria_pal_raster_tests
	./bin/maria_vblank_dpp_tests
	./bin/cartridge_bankset_tests
	./bin/maria_dll_latch_tests
	./bin/cpu_arithmetic_matrix_tests
	./bin/pokey_init_irq_tests
	./bin/tia_trigger_latch_tests
	./bin/maria_bus_window_tests
	./bin/cpu_bus_resume_tests
	./bin/cpu_nmi_hijack_tests
	./bin/high_score_cartridge_tests
	./bin/ym2151_tests
	./bin/expansion_board_tests
	./bin/pokey_irq_wiring_tests
	./bin/fm_resampler_tests
	./bin/covox_tests
	./bin/paddle_tests
	./bin/inptctrl_mode_tests
	./bin/maria_raster_palette_tests
	./bin/cpu_bus_matrix_tests
	./bin/boot_stage_tests
	./bin/pokey_timer_phase_tests
	./bin/difficulty_switch_tests
	./bin/pokey_output_tests
	./bin/cpu_irq_poll_tests
clean:
	rm -rf build lib bin
-include $(CORE_OBJ:.o=.d) $(FRONT_OBJ:.o=.d)

# CP14: seven-cycle HBLANK head-start before MARIA DMA.
bin/maria_phase_start_tests: tests/maria_phase_start_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

# CP14: standalone native POKEY register/polynomial test.
bin/pokey_polynomial_tests: tests/pokey_polynomial_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

# CP14: NMOS taken-branch and BRK bus-access regression.
bin/cpu_branch_brk_bus_tests: tests/cpu_branch_brk_bus_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/bios_bypass_tests: tests/bios_bypass_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
# CP15 power-on input line regression; no external ROMs required.
bin/reset_input_defaults_tests: tests/reset_input_defaults_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
bin/riot_phase_visibility_tests: tests/riot_phase_visibility_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
# CP15 stable NMOS LAS opcode regression, pure synthetic ROM.
bin/cpu_las_tests: tests/cpu_las_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
# CP15 NMOS IRQ bus-visible discarded fetches.
bin/cpu_irq_bus_fetch_tests: tests/cpu_irq_bus_fetch_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

# CP18: observable NMOS JSR/RTS/PLA bus access regression.
bin/cpu_stack_bus_phase_tests: tests/cpu_stack_bus_phase_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/pokey_highpass_tests: tests/pokey_highpass_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

# CP24–CP33 hardware regressions.
bin/cartridge_bankset_tests: tests/cartridge_bankset_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/maria_dll_latch_tests: tests/maria_dll_latch_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/cpu_arithmetic_matrix_tests: tests/cpu_arithmetic_matrix_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)


bin/pokey_init_irq_tests: tests/pokey_init_irq_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/tia_trigger_latch_tests: tests/tia_trigger_latch_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/maria_raster_palette_tests: tests/maria_raster_palette_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/rom_boot_stage: tools/rom_boot_stage.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/cpu_bus_matrix_tests: tests/cpu_bus_matrix_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/boot_stage_tests: tests/boot_stage_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/pokey_timer_phase_tests: tests/pokey_timer_phase_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/difficulty_switch_tests: tests/difficulty_switch_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/pokey_output_tests: tests/pokey_output_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/cpu_irq_poll_tests: tests/cpu_irq_poll_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/lightgun_tests: tests/lightgun_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/cpu_nmi_hijack_tests: tests/cpu_nmi_hijack_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/high_score_cartridge_tests: tests/high_score_cartridge_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/ym2151_tests: tests/ym2151_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/expansion_board_tests: tests/expansion_board_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/pokey_irq_wiring_tests: tests/pokey_irq_wiring_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/fm_resampler_tests: tests/fm_resampler_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)


bin/covox_tests: tests/covox_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)


bin/paddle_tests: tests/paddle_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP82 hardware-focused internal regressions.
bin/tia_mode_decode_tests: tests/tia_mode_decode_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)
bin/maria_first_dma_tests: tests/maria_first_dma_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/maria_slow_halt_tests: tests/maria_slow_halt_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/riot_wrap_collision_tests: tests/riot_wrap_collision_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/maria_doublewide_boundary_tests: tests/maria_doublewide_boundary_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

bin/cartridge_legacy_layout_tests: tests/cartridge_legacy_layout_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP85 TIA digital circuit and PCM integration
bin/tia_audio_circuit_tests: tests/tia_audio_circuit_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP87 physical frame-boundary CPU fixture
bin/maria_frame_boundary_tests: tests/maria_frame_boundary_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/maria_dma_fetch_boundary_tests: tests/maria_dma_fetch_boundary_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)

# CP90 XM control latch regression.
bin/xm_control_lock_tests: tests/xm_control_lock_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/legacy_xm_linear_rom_tests: tests/legacy_xm_linear_rom_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)


bin/lightgun_raster_carry_tests: tests/lightgun_raster_carry_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/regional_bios_storage_tests: tests/regional_bios_storage_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core -Wl,-rpath,'$$ORIGIN/../lib'

bin/pal_bios_no_cart_tests: tests/pal_bios_no_cart_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core -Wl,-rpath,'$$ORIGIN/../lib'

bin/pokey_serial_tests: tests/pokey_serial_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/pokey_twotone_tests: tests/pokey_twotone_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/pokey_serial_reset_tests: tests/pokey_serial_reset_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

bin/pokey_reload_timing_tests: tests/pokey_reload_timing_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

# CP99: SOUPER board and CPU/MARIA bus integration
bin/cartridge_souper_tests: tests/cartridge_souper_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP100: time-weighted POKEY PCM integration
bin/pokey_pcm_integration_tests: tests/pokey_pcm_integration_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

bin/maria_header_boundary_tests: tests/maria_header_boundary_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP103: RIOT physical pin readback vs output latch
bin/riot_pin_readback_tests: tests/riot_pin_readback_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP104: staggered POKEY audio polynomial distribution.
bin/pokey_noise_phase_tests: tests/pokey_noise_phase_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

# CP105: delayed high-pass propagation and half-clock PCM integration.
bin/pokey_hpf_delay_tests: tests/pokey_hpf_delay_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

# CP106: pin-level POKEY receive and external clock regression.
bin/pokey_serial_input_tests: tests/pokey_serial_input_tests.cpp src/core/Pokey.cpp
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^

# CP110: incomplete cartridge geometry must not become a false mapper pass.
bin/cartridge_incomplete_geometry_tests: tests/cartridge_incomplete_geometry_tests.cpp $(filter-out build/core/CoreApi.o,$(CORE_OBJ))
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $^ $(LDLIBS_CORE)

.PHONY: gui-desktop-smoke
gui-desktop-smoke: bin/Cipher7800
	bash tools/desktop_ui_smoke.sh
