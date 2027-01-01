CC     ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -g

BUILD := build

ASM      := $(BUILD)/asm
ASM_SRCS := $(wildcard tools/asm/*.c)
ASM_OBJS := $(ASM_SRCS:%.c=$(BUILD)/%.o)

.PHONY: all asm test clean

all: asm

asm: $(ASM)

$(ASM): $(ASM_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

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
	rm -rf $(BUILD)

-include $(ASM_OBJS:.o=.d)