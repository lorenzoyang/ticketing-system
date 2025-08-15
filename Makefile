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

# Compile client object files
$(BUILD_DIR)/client/%.o: $(CLIENT_DIR)/%.c | $(BUILD_DIR)/client
	$(CC) $(CFLAGS) -c $< -o $@

# Compile server object files
$(BUILD_DIR)/server/%.o: $(SERVER_DIR)/%.c | $(BUILD_DIR)/server
	$(CC) $(CFLAGS) -c $< -o $@

# Compile common object files
$(BUILD_DIR)/common/%.o: $(COMMON_DIR)/%.c | $(BUILD_DIR)/common
	$(CC) $(CFLAGS) -c $< -o $@

# Individual targets
client: $(CLIENT_TARGET)
server: $(SERVER_TARGET)

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Rebuild everything
rebuild: clean all

# Create build directory if it doesn't exist
.PHONY: all client server clean rebuild

# Dependency tracking (optional but recommended)
-include $(CLIENT_OBJS:.o=.d)
-include $(SERVER_OBJS:.o=.d)
-include $(COMMON_OBJS:.o=.d)

# Generate dependency files
$(BUILD_DIR)/client/%.d: $(CLIENT_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MM -MT $(BUILD_DIR)/client/$*.o $< > $@

$(BUILD_DIR)/server/%.d: $(SERVER_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MM -MT $(BUILD_DIR)/server/$*.o $< > $@

$(BUILD_DIR)/common/%.d: $(COMMON_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MM -MT $(BUILD_DIR)/common/$*.o $< > $@