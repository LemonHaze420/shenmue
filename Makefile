GDI ?= $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
MODS ?= 0
JOBS ?= 4
BUILD ?= build/$@
OUT ?= $(BUILD)/disc
PYTHON ?= python3
export GDI FILES PATCHES

s1 := dc-s1-us dc-s1-us-shenmue dc-s1-jp dc-s1-passport
s2 := dc-s2-gamejam dc-s2-jp-1001 dc-s2-us dc-s2-eu

.PHONY: help dc-ws $(s1) $(s2) check-gdi dc-compiler
help:
	@echo 'make <target> GDI="path/to/disc.gdi" [MODS=1] [FILES=dir] [PATCHES=dir] [OUT=dir]'
	@echo 'dc-ws (without MODS)'
	@echo '$(s1)'
	@echo '$(s2)'

check-gdi:
	@test -f "$$GDI" || { echo 'Specify GDI="path/to/disc.gdi"' >&2; exit 1; }
	@case "$(MODS)" in 0|1) ;; *) echo 'Use MODS=0 or MODS=1' >&2; exit 1;; esac

ifeq ($(MODS),1)
ifneq ($(filter dc-ws,$(MAKECMDGOALS)),)
$(error dc-ws has no mods menu. Use MODS=0)
endif
endif

dc-ws: version = WS_DC
$(s1): version = S1_DC_$(subst -,_,$(@:dc-s1-%=%))
$(s2): version = S2_DC_$(subst -,_,$(@:dc-s2-%=%))
dc-ws $(s1): executable = shenmue1_dc
$(s2): executable = shenmue2_dc
dc-ws $(s1): settings = SHENMUE_DC_SHC_ROOT SHENMUE_DC_SHC_S1_ROOT \
	SHENMUE_DC_SDK_INCLUDE_DIR SHENMUE_DC_SDK_RELEASE_LIBRARY_DIRS
$(s2): settings = SHENMUE_DC_TOOLCHAIN_ROOT SHENMUE_EVENT_TOOLCHAIN_CACHE SHENMUE_EVENT_RUNTIME_TOOLCHAIN_CACHE SHENMUE_DC_SYSROF_LIBRARIES
flags = $(foreach key,SHENMUE_DC_SDK_LIBRARY_DIR $(settings),$(if $($(key)),"-D$(key)=$($(key))"))

ifeq ($(SHENMUE_EVENT_TOOLCHAIN_CACHE),)
$(s2): dc-compiler
dc-s2-eu: runtime = shenmue_event_runtime_gcc shenmue_event_newlib_190
dc-compiler: check-gdi
	cmake -S . -B build/s2-dc-compiler -G "Unix Makefiles" -DSHENMUE_BUILD_S2_DC_COMPILER=ON \
		$(if $(SHENMUE_DC_TOOLCHAIN_ROOT),"-DSHENMUE_DC_TOOLCHAIN_ROOT=$(SHENMUE_DC_TOOLCHAIN_ROOT)")
	cmake --build build/s2-dc-compiler --parallel $(JOBS) --target shenmue_event_gcc shenmue_event_newlib $(runtime)
endif

dc-ws $(s1) $(s2): check-gdi
	cmake -S . -B "$(BUILD)" -G Ninja -DCMAKE_BUILD_TYPE=Release $(flags) $(CMAKE_ARGS) \
		-DVERSION=$(version) -DPLATFORM=DC -DSHENMUE_DC_MODS=$(MODS) \
		-DSHENMUE_DC_MATCH_REFERENCE:FILEPATH="$$(realpath "$$GDI")"
	cmake --build "$(BUILD)" --parallel $(JOBS) --target $(executable)
	$(PYTHON) tools/dc/build_disc.py --gdi "$$GDI" --binary "$(BUILD)/1ST_READ.BIN" --output "$(OUT)" \
		$${FILES:+--files "$$FILES"} $${PATCHES:+--patches "$$PATCHES"}
