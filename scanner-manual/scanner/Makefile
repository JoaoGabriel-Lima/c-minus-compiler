CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

SRC_DIR = src
BIN_DIR = bin
EXEEXT = $(if $(filter Windows_NT,$(OS)),.exe,)
TARGET = $(BIN_DIR)/scanner$(EXEEXT)

all: $(TARGET)

$(TARGET): $(SRC_DIR)/scanner.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BIN_DIR):
	@mkdir -p $@

clean:
	rm -f scanner scanner.exe $(TARGET)
	@rmdir $(BIN_DIR) 2>/dev/null || true

.PHONY: all clean
