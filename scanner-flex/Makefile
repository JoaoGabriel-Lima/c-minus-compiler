CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
EXEEXT = $(if $(filter Windows_NT,$(OS)),.exe,)
TARGET = $(BIN_DIR)/scanner$(EXEEXT)
LEXER_C = $(BUILD_DIR)/lex.yy.c

all: $(TARGET)

$(TARGET): $(LEXER_C) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(LEXER_C) -o $@

$(LEXER_C): $(SRC_DIR)/scanner.l | $(BUILD_DIR)
	flex -o $@ $<

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

clean:
	rm -f scanner scanner.exe lex.yy.c $(TARGET) $(LEXER_C)
	@rmdir $(BIN_DIR) $(BUILD_DIR) 2>/dev/null || true

.PHONY: all clean
