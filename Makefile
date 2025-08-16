# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Isrc/common

# Directories
SRC_DIR = src
BUILD_DIR = build
CLIENT_DIR = $(SRC_DIR)/client
SERVER_DIR = $(SRC_DIR)/server
COMMON_DIR = $(SRC_DIR)/common

# Source files
CLIENT_SRCS = $(wildcard $(CLIENT_DIR)/*.c)
SERVER_SRCS = $(wildcard $(SERVER_DIR)/*.c)
COMMON_SRCS = $(wildcard $(COMMON_DIR)/*.c)

# Object files
CLIENT_OBJS = $(CLIENT_SRCS:$(CLIENT_DIR)/%.c=$(BUILD_DIR)/client/%.o)
SERVER_OBJS = $(SERVER_SRCS:$(SERVER_DIR)/%.c=$(BUILD_DIR)/server/%.o)
COMMON_OBJS = $(COMMON_SRCS:$(COMMON_DIR)/%.c=$(BUILD_DIR)/common/%.o)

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

# Build client executable
$(CLIENT_TARGET): $(CLIENT_OBJS) $(COMMON_OBJS) | $(BUILD_DIR)
	$(CC) $(CLIENT_OBJS) $(COMMON_OBJS) -o $@

# Build server executable
$(SERVER_TARGET): $(SERVER_OBJS) $(COMMON_OBJS) | $(BUILD_DIR)
	$(CC) $(SERVER_OBJS) $(COMMON_OBJS) -o $@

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
endif
endif
endif