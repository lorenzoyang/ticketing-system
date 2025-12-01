CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Isrc/common -Ilib/cjson

# Directory principali del progetto
SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib
# Sottodirectory specifiche per client, server, codice comune e la libreria cJSON
CLIENT_DIR = $(SRC_DIR)/client
SERVER_DIR = $(SRC_DIR)/server
COMMON_DIR = $(SRC_DIR)/common
CJSON_DIR = $(LIB_DIR)/cjson

# Individuazione dei File Sorgente
CLIENT_SRCS = $(shell find $(CLIENT_DIR) -name "*.c")
SERVER_SRCS = $(shell find $(SERVER_DIR) -name "*.c")
COMMON_SRCS = $(wildcard $(COMMON_DIR)/*.c)
CJSON_SRCS = $(wildcard $(CJSON_DIR)/*.c)

# Definizione dei File Oggetto
# Converte la lista dei file sorgente del client (.c) in una lista di file oggetto (.o)
# che verranno creati nella directory di build. Esempio: src/client/main.c -> build/client/main.o
CLIENT_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(CLIENT_SRCS))
SERVER_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SERVER_SRCS))
COMMON_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(COMMON_SRCS))
CJSON_OBJS  = $(patsubst $(LIB_DIR)/%.c,$(BUILD_DIR)/lib/%.o,$(CJSON_SRCS))

# Definizione degli Eseguibili Finali
CLIENT_TARGET = $(BUILD_DIR)/clientapp
SERVER_TARGET = $(BUILD_DIR)/serverapp

# Obiettivo di default
all: $(CLIENT_TARGET) $(SERVER_TARGET)

# Regola per costruire l'eseguibile del client
$(CLIENT_TARGET): $(CLIENT_OBJS) $(COMMON_OBJS) $(CJSON_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Regola per costruire l'eseguibile del server
$(SERVER_TARGET): $(SERVER_OBJS) $(COMMON_OBJS) $(CJSON_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Regola "pattern" per compilare un file .c da 'src' in un file .o in 'build'
# Questa regola viene usata per ogni file .o che deve essere creato da un .c in src/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Regola "pattern" per compilare un file .c da 'lib' in un file .o in 'build/lib'
# Simile alla precedente, ma per i file della directory lib/.
$(BUILD_DIR)/lib/%.o: $(LIB_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Regola per eseguire il server
run-server: $(SERVER_TARGET)
	@echo "Starting server..."
	@cd $(BUILD_DIR) && ./serverapp || { echo "Server failed to start"; exit 1; }

# Regola per eseguire il client
run-client: $(CLIENT_TARGET)
	@echo "Starting client..."
	@cd $(BUILD_DIR) && ./clientapp || { echo "Client failed to start"; exit 1; }

# Regola per pulire i file generati dalla compilazione
clean:
	rm -rf $(BUILD_DIR)

# Regola per ricostruire tutto da capo (pulisce e poi compila)
rebuild: clean all

# Regola di aiuto per mostrare i comandi disponibili
help:
	@echo "Available targets:"
	@echo "  all         - Build both client and server (default)"
	@echo "  run-server  - Build and run server (run this first!)"
	@echo "  run-client  - Build and run client (run in separate terminal)"
	@echo "  clean       - Remove all build artifacts"
	@echo "  rebuild     - Clean and rebuild everything"
	@echo "  help        - Show this help message"
	@echo ""
	@echo "Usage example:"
	@echo "  Terminal 1: make run-server"
	@echo "  Terminal 2: make run-client"

# Dichiara che questi target non sono nomi di file reali.
# Serve a evitare conflitti se esistesse un file chiamato 'clean', 'all', ecc.
.PHONY: all clean rebuild run-server run-client help

# Dependency tracking
# Questa sezione include automaticamente i file di dipendenze (.d) creati dal compilatore.
# Questo permette a 'make' di ricompilare un file .c se un header (.h) da cui dipende viene modificato.
# Non viene eseguita se il comando è 'make clean' o 'make rebuild'.
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(MAKECMDGOALS),rebuild)
DEPS = $(CLIENT_OBJS:.o=.d) $(SERVER_OBJS:.o=.d) $(COMMON_OBJS:.o=.d) $(CJSON_OBJS:.o=.d)
-include $(DEPS)
endif
endif