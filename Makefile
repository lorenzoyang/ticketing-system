# compilatore e flags
CC := gcc
CFLAGS := -Wall -Wextra -std=c99
CPPFLAGS := -Isrc/common -Ilib/cjson
BUILD := build

# eseguibili finali
CLIENT_TARGET := $(BUILD)/clientapp
SERVER_TARGET := $(BUILD)/serverapp

# file sorgenti
COMMON_SRCS := $(wildcard src/common/*.c)
CLIENT_SRCS := $(shell find src/client -name '*.c')
SERVER_SRCS := $(shell find src/server -name '*.c')
CJSON_SRCS := $(wildcard lib/cjson/*.c)

# funzione per la conversione .c -> .o
to_obj = $(patsubst %.c,$(BUILD)/%.o,$(1))

COMMON_OBJS := $(call to_obj,$(COMMON_SRCS))
CLIENT_OBJS := $(call to_obj,$(CLIENT_SRCS))
SERVER_OBJS := $(call to_obj,$(SERVER_SRCS))
CJSON_OBJS := $(call to_obj,$(CJSON_SRCS))

# tutti i file oggetto (utile per clean e dipendenze)
ALL_OBJS := $(COMMON_OBJS) $(CLIENT_OBJS) $(SERVER_OBJS) $(CJSON_OBJS)
# file di dipendenze generati automaticamente (-MMD)
DEPS := $(ALL_OBJS:.o=.d)

# compila sia client che server
all: $(CLIENT_TARGET) $(SERVER_TARGET)

# link degli eseguibili
$(CLIENT_TARGET): $(CLIENT_OBJS) $(COMMON_OBJS) $(CJSON_OBJS)
	$(CC) $(CFLAGS) $^ -o $@
$(SERVER_TARGET): $(SERVER_OBJS) $(COMMON_OBJS) $(CJSON_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# compilazione dei file .c
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run-server: $(SERVER_TARGET)
	@cd $(BUILD) && ./serverapp

run-client: $(CLIENT_TARGET)
	@cd $(BUILD) && ./clientapp

clean:
	rm -rf $(BUILD)

rebuild: clean all

help:
	@echo "Targets: all (default), run-server, run-client, clean, rebuild, help"

# target che non corrispondono a file reali
.PHONY: all run-server run-client clean rebuild help

# inclusione delle dipendenze sugli header
# il '-' evita errori se i file .d non esistono ancora
-include $(DEPS)
