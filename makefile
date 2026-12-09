CC := gcc
DBG := gdb

SRC := src
BUILD := build

COMP_FLAGS := -Wall -Wextra -std=gnu23
LINK_FLAGS :=

ifeq ($(DEBUG), 1)
	# DEBUG build flags, used when calling `make DEBUG=1`.
	# You shouldn't delete -g as it adds debug symbols to the output.
	COMP_FLAGS += -g
	# Where debug builds will go
	BUILD_DIR := $(BUILD)/debug
	# Run command when launching with debug mode
	RUN_COMMAND = $(DBG) $(OUTPUT)
else ifeq ($(RELEASE), 1)
	# RELEASE build flags, used when calling `make RELEASE=1`. (NDEBUG is for assert(condition))
	COMP_FLAGS += -O3 -DNDEBUG
	# Where the RELEASE builds will go
	BUILD_DIR := $(BUILD)/release
	# Run command when launching with release mode
	RUN_COMMAND = $(OUTPUT)
else
	# default build flags, used when calling `make` without RELEASE or DEBUG
	COMP_FLAGS += -O1
	# Where default builds will go
	BUILD_DIR := $(BUILD)/normal
	# Run command when launching with the default mode
	RUN_COMMAND = $(OUTPUT)
endif

OUTPUT := $(BUILD_DIR)/main

INPUT_FILES := $(shell find $(SRC) -name "*.c")
OUTPUT_FILES := $(patsubst $(SRC)/%.c, $(BUILD_DIR)/%.o, $(INPUT_FILES))

.PHONY: all clean run touch_all build_all run_all

all: $(OUTPUT)

$(OUTPUT): $(OUTPUT_FILES)
	$(CC) -o $@ $^ $(LINK_FLAGS)

$(BUILD_DIR)/%.o: $(SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c -o $@ $(COMP_FLAGS) -MMD -MP $<

clean:
	@rm -rf $(BUILD)

run: all
	$(RUN_COMMAND) $(ARGS)

# this rule allows you to do `make touch_all` and on next `make`/`make run` since the files "changed" make will recompile them all.
touch_all:
	@touch $(INPUT_FILES)

# rebuild entire project
build_all: clean
	$(MAKE) all

# rebuild then rerun entire project
run_all: build_all
	$(MAKE) run

-include $(OUTPUT_FILES:.o=.d)
