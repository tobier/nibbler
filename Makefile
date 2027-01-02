CC     ?= cc
CFLAGS ?= -std=gnu11 -Wall -Wextra -Wpedantic -g

ifdef DEBUG
BUILD  := build/debug
CFLAGS += -DDEV_DEBUG
else
BUILD  := build
endif

ASM      := $(BUILD)/asm
ASM_SRCS := $(wildcard tools/asm/*.c)
ASM_OBJS := $(ASM_SRCS:%.c=$(BUILD)/%.o)

.PHONY: all asm debug run-debug test clean

all: asm

asm: $(ASM) ; @:

$(ASM): $(ASM_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

# Build with DEV_DEBUG defined, as build/debug/asm
debug:
	@$(MAKE) --no-print-directory DEBUG=1 asm

# Usage: make run-debug SRC=tests/asm/ldi.asm
run-debug: debug
	@test -n "$(SRC)" || { echo "usage: make run-debug SRC=file.asm"; exit 1; }
	@./build/debug/asm $(SRC) build/debug/out.bin

test: $(ASM)
	@mkdir -p $(BUILD)/tests
	@fail=0; \
	for src in tests/asm/*.asm; do \
		name=$$(basename $$src .asm); \
		out=$(BUILD)/tests/$$name.bin; \
		rm -f $$out; \
		if $(ASM) $$src $$out && cmp -s tests/asm/$$name.bin $$out; then \
			echo "PASS $$name"; \
		else \
			echo "FAIL $$name"; fail=1; \
		fi; \
	done; \
	exit $$fail

clean:
	@rm -rf build

-include $(ASM_OBJS:.o=.d)