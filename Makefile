# Cipher7800 - portable shared core and Linux/X11 frontend; no generated files tracked.
CXX ?= g++
CC ?= gcc
CXXFLAGS ?= -std=c++17 -O2 -g -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc -Iinclude
LDLIBS_FRONT = -lX11 -ldl -pthread
CORE_SRC := $(wildcard src/core/*.cpp)
CORE_OBJ := $(patsubst src/%.cpp,build/%.o,$(CORE_SRC))
FRONT_SRC := $(wildcard src/frontend/*.cpp) src/main.cpp
FRONT_OBJ := $(patsubst src/%.cpp,build/%.o,$(FRONT_SRC))
LDLIBS_CORE = -lminizip -lz
SHARED = lib/libCipher7800Core.so.1.0.0
RUNPATH = -Wl,-rpath,'$$ORIGIN/../lib'
.PHONY: all emulator dev-tools clean test run gui-smoke gui-zip-smoke check-abi core frontend
# Normal builds produce ONLY the frontend and its versioned shared core.
all: emulator
emulator: bin/Cipher7800
# Diagnostic tools are opt-in (build.sh), never produced by the emulator-only build.
dev-tools: bin/maria_trace_dump bin/frame_timing_dump bin/rom_boot_audit bin/rom_interaction_probe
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
bin/cpu_nmos_extended_tests: tests/cpu_nmos_extended_tests.cpp lib/libCipher7800Core.so
	@mkdir -p bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< -Llib -lCipher7800Core $(RUNPATH)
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
	xvfb-run -a sh -c './bin/Cipher7800 > /tmp/cipher7800_gui_smoke.log 2>&1 & pid=$$!; ./bin/gui_smoke; result=$$?; kill $$pid 2>/dev/null || true; wait $$pid 2>/dev/null || true; exit $$result'
test: bin/rom_zip_loading_tests bin/pokey_highpass_tests bin/cpu_stack_bus_phase_tests bin/cpu_nop_discarded_read_tests bin/tia_input_read_alias_tests bin/pokey_4000_mirror_tests bin/cartridge_manual_bank6_tests bin/cpu_irq_bus_fetch_tests bin/cpu_las_tests bin/riot_phase_visibility_tests bin/reset_input_defaults_tests bin/bios_bypass_tests bin/cpu_branch_brk_bus_tests bin/pokey_polynomial_tests bin/maria_phase_start_tests bin/cpu_nmos_immediate_tests bin/cpu_bus_dummy_tests bin/cpu_irq_pipeline_tests bin/cartridge_activision_absolute_tests bin/cpu_nmos_extended_tests bin/pokey_cart_tests bin/core_tests bin/cpu_tests bin/cpu_decimal_tests bin/abi_smoke bin/maria_tests bin/riot_tests bin/audio_tests bin/maria_extended_tests bin/maria_pipeline_tests bin/io_waitstate_tests bin/input_ports_tests bin/maria_character_map_tests bin/maria_write_mode_tests bin/maria_wrap_tests bin/riot_clock_tests bin/wsync_frame_tests bin/riot_pa7_irq_tests bin/maria_dma_budget_tests bin/frame_timing_tests bin/cartridge_mapper_variants_tests bin/riot_prescaler_restore_tests bin/maria_line_detail_tests bin/audio_mode_families_tests bin/maria_dma_stop_tests bin/maria_physical_lineram_tests bin/maria_pal_raster_tests bin/maria_vblank_dpp_tests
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
