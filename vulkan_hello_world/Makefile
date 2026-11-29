CC := ccache gcc

SRC_DIR := src
BUILD_DIR := build
SRC := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP := $(OBJ:.o=.d)

PKG = glfw3 vulkan shaderc
PKG_CFLAGS = $(shell pkg-config --cflags $(PKG))
PKG_LDFLAGS = $(shell pkg-config --libs $(PKG))

CSTD := -std=c23
WARN = -Wall -Wextra -Wpedantic -Werror

LOG_LEVEL ?= 0

ASSET_DIR := $(CURDIR)/assets
SHADER_DIR := $(CURDIR)/$(SRC_DIR)/shaders

CPPFLAGS := -I$(SRC_DIR) -Ilibraries -DLOG_LEVEL=$(LOG_LEVEL) -DASSET_DIR=\"$(ASSET_DIR)\" -DSHADER_DIR=\"$(SHADER_DIR)\"
CFLAGS := $(CSTD) $(WARN) $(PKG_CFLAGS) -MMD -MP
LDFLAGS := -lm $(PKG_LDFLAGS)

TARGET := vulkan_hello_world

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

debug: CFLAGS += -g -fsanitize=address,undefined
debug: LDFLAGS += -fsanitize=address,undefined
debug: $(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

fix:
	find src/ \( -name "*.h" -o -name "*.c" \) -exec clang-format -i {} \+

.PHONY: all clean

-include $(DEP)
