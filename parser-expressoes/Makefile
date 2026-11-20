CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
EXEEXT = $(if $(filter Windows_NT,$(OS)),.exe,)
TARGET = $(BIN_DIR)/analisador$(EXEEXT)
OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/lexer.o $(BUILD_DIR)/parser.o

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJECTS): $(SRC_DIR)/lexer.h
$(BUILD_DIR)/main.o $(BUILD_DIR)/parser.o: $(SRC_DIR)/parser.h

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

clean:
	rm -f analisador analisador.exe $(SRC_DIR)/*.o $(TARGET) $(OBJECTS)
	@rmdir $(BIN_DIR) $(BUILD_DIR) 2>/dev/null || true

.PHONY: all clean
