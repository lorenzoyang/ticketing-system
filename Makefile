# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Isrc/common -Ilib/cjson

# Directories
SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib
CLIENT_DIR = $(SRC_DIR)/client
SERVER_DIR = $(SRC_DIR)/server
COMMON_DIR = $(SRC_DIR)/common
CJSON_DIR = $(LIB_DIR)/cjson

# Source files
CLIENT_SRCS = $(wildcard $(CLIENT_DIR)/*.c)
SERVER_SRCS = $(wildcard $(SERVER_DIR)/*.c)
COMMON_SRCS = $(wildcard $(COMMON_DIR)/*.c)
CJSON_SRCS = $(wildcard $(CJSON_DIR)/*.c)

# Object files
CLIENT_OBJS = $(CLIENT_SRCS:$(CLIENT_DIR)/%.c=$(BUILD_DIR)/client/%.o)
SERVER_OBJS = $(SERVER_SRCS:$(SERVER_DIR)/%.c=$(BUILD_DIR)/server/%.o)
COMMON_OBJS = $(COMMON_SRCS:$(COMMON_DIR)/%.c=$(BUILD_DIR)/common/%.o)
CJSON_OBJS = $(CJSON_SRCS:$(CJSON_DIR)/%.c=$(BUILD_DIR)/lib/cjson/%.o)

# Target executables
CLIENT_TARGET = $(BUILD_DIR)/client.exe
SERVER_TARGET = $(BUILD_DIR)/server.exe

# Default target
all: $(CLIENT_TARGET) $(SERVER_TARGET)

# Create build directories
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/client:
	mkdir -p $(BUILD_DIR)/client

$(BUILD_DIR)/server:
	mkdir -p $(BUILD_DIR)/server

$(BUILD_DIR)/common:
	mkdir -p $(BUILD_DIR)/common

$(BUILD_DIR)/lib/cjson:
	mkdir -p $(BUILD_DIR)/lib/cjson

# Build client executable
$(CLIENT_TARGET): $(CLIENT_OBJS) $(COMMON_OBJS) $(CJSON_OBJS) | $(BUILD_DIR)
	$(CC) $(CLIENT_OBJS) $(COMMON_OBJS) $(CJSON_OBJS) -o $@

# Build server executable
$(SERVER_TARGET): $(SERVER_OBJS) $(COMMON_OBJS) $(CJSON_OBJS) | $(BUILD_DIR)
	$(CC) $(SERVER_OBJS) $(COMMON_OBJS) $(CJSON_OBJS) -o $@

# Compile client object files with automatic dependency generation
$(BUILD_DIR)/client/%.o: $(CLIENT_DIR)/%.c | $(BUILD_DIR)/client
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Compile server object files with automatic dependency generation
$(BUILD_DIR)/server/%.o: $(SERVER_DIR)/%.c | $(BUILD_DIR)/server
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Compile common object files with automatic dependency generation
$(BUILD_DIR)/common/%.o: $(COMMON_DIR)/%.c | $(BUILD_DIR)/common
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Compile cJSON object files with automatic dependency generation
$(BUILD_DIR)/lib/cjson/%.o: $(CJSON_DIR)/%.c | $(BUILD_DIR)/lib/cjson
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Individual targets
client: $(CLIENT_TARGET)
server: $(SERVER_TARGET)

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Rebuild everything
rebuild: clean all

# Force rebuild (ignores dependencies)
force-rebuild:
	rm -rf $(BUILD_DIR)
	$(MAKE) all

# Create build directory if it doesn't exist
.PHONY: all client server clean rebuild force-rebuild

# Dependency tracking - only include when not cleaning
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(MAKECMDGOALS),rebuild)
ifneq ($(MAKECMDGOALS),force-rebuild)
# Use wildcard to only include existing dependency files
-include $(wildcard $(BUILD_DIR)/client/*.d)
-include $(wildcard $(BUILD_DIR)/server/*.d)
-include $(wildcard $(BUILD_DIR)/common/*.d)
-include $(wildcard $(BUILD_DIR)/lib/cjson/*.d)
endif
endif
endif