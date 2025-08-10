# Compiler and flags
CC     := gcc
LDFLAGS := -lcurl
CFLAGS_RELEASE := -Wall -Wextra -O2 -I./cJSON
CFLAGS_DEBUG   := -Wall -Wextra -O0 -g -I./cJSON

# Sources
SRC := main.c cJSON/cJSON.c cJSON/cJSON_Utils.c

OBJ_RELEASE := $(patsubst %.c,build/release/%.o,$(SRC))
OBJ_DEBUG   := $(patsubst %.c,build/debug/%.o,$(SRC))

CCDB_RELEASE := build/compile_commands_release.json
CCDB_DEBUG := build/compile_commands_debug.json

# Output binary path
TARGET_RELEASE := bin/meaning
TARGET_DEBUG   := bin/meaning_debug

# Build rules
all: release
release: CFLAGS := $(CFLAGS_RELEASE)
release: OBJ := $(OBJ_RELEASE)
release: $(TARGET_RELEASE)

$(TARGET_RELEASE): $(OBJ_RELEASE)
	@mkdir -p $(dir $@)
	$(CC) $(OBJ_RELEASE) -o $@ $(LDFLAGS)

# Debug build
debug: CFLAGS := $(CFLAGS_DEBUG)
debug: OBJ := $(OBJ_DEBUG)
debug: $(TARGET_DEBUG)

$(TARGET_DEBUG): $(OBJ_DEBUG)
	@mkdir -p $(dir $@)
	$(CC) $(OBJ_DEBUG) -o $@ $(LDFLAGS)

# Compile source to object in build/
build/release/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS_RELEASE) -c $< -o $@

build/debug/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS_DEBUG) -c $< -o $@

clean:
	rm -rf build bin

release_bear: clean
	@mkdir -p build
	bear --output $(CCDB_RELEASE) -- make release

debug_bear: clean
	@mkdir -p build
	bear --output $(CCDB_DEBUG) -- make debug

.PHONY: all clean debug release release_bear debug_beare
