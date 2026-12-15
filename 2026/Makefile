CC            := gcc
CFLAGS_COMMON := -std=c11 -Wall -Wextra -Wpedantic -Iinclude

# Build mode: debug (default) or release
MODE ?= debug

ifeq ($(MODE),release)
    CFLAGS    := $(CFLAGS_COMMON) -O2 -DNDEBUG
    LDFLAGS   :=
    BUILD_DIR := build/release
else
    CFLAGS    := $(CFLAGS_COMMON) -g -O0 -fsanitize=address,undefined
    LDFLAGS   := -fsanitize=address,undefined
    BUILD_DIR := build/debug
endif

# Shared utility object (optional: compiles if src/utils.c exists)
UTILS_SRC := $(wildcard src/utils.c)
UTILS_OBJ := $(if $(UTILS_SRC),$(BUILD_DIR)/utils.o,)

# Default day if none specified
DAY  ?= 01
BIN  := $(BUILD_DIR)/day$(DAY)

.PHONY: all build run release clean

all: build

# Compile shared utils.c
$(BUILD_DIR)/utils.o: src/utils.c $(wildcard include/*.h) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile dayXX.c into an object file
$(BUILD_DIR)/day%.o: src/day%.c $(wildcard include/*.h) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Link dayXX.o (and utils.o if present) into the final binary
$(BUILD_DIR)/day%: $(BUILD_DIR)/day%.o $(UTILS_OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

# Ensure build directory exists
$(BUILD_DIR):
	mkdir -p $@

# Convenience targets
build: $(BIN)

run: $(BIN)
	./$(BIN) $(ARGS)

release:
	$(MAKE) run DAY=$(DAY) MODE=release ARGS="$(ARGS)"

clean:
	rm -rf build
