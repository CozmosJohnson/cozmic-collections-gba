PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
GBAFIX  := $(DEVKITPRO)/tools/bin/gbafix

TARGET  := cozmic_collections
BUILD_DIR := build

SRCS := src/main.c
OBJS := $(SRCS:src/%.c=$(BUILD_DIR)/%.o)

CFLAGS := -mcpu=arm7tdmi -mtune=arm7tdmi -O2 -Wall -Wextra -ffreestanding
LDFLAGS := -mcpu=arm7tdmi -nostartfiles -Wl,-Ttext=0x08000000

all: $(BUILD_DIR)/$(TARGET).gba

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/$(TARGET).gba: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	$(GBAFIX) $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
