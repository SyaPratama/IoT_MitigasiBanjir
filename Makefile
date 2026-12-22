.PHONY: chips clean-chips

CHIPS = wemos-d1-mini oh49e bmp280
CHIP_WASM = $(addprefix chips/,$(addsuffix .chip.wasm,$(CHIPS)))
WASM_FLAGS = --target=wasm32-unknown-unknown -nostdlib -O2 -Wl,--no-entry -Wl,--export-table -Wl,--import-memory

chips: $(CHIP_WASM)

chips/%.chip.wasm: chips/%.c chips/include/wokwi-api.h chips/include/graphics.h
	clang $(WASM_FLAGS) -Ichips/include -o $@ $<

clean-chips:
	rm -f $(CHIP_WASM)
