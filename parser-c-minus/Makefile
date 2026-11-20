CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare -O2
BISON ?= bison
FLEX ?= flex

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
EXEEXT = $(if $(filter Windows_NT,$(OS)),.exe,)
TARGET = $(BIN_DIR)/analisador$(EXEEXT)
PARSER_C = $(BUILD_DIR)/parser.tab.c
PARSER_H = $(BUILD_DIR)/parser.tab.h
LEXER_C = $(BUILD_DIR)/lex.yy.c

all: $(TARGET)

$(TARGET): $(PARSER_C) $(LEXER_C) $(SRC_DIR)/main.c $(SRC_DIR)/arvore.c $(SRC_DIR)/arvore.h | $(BIN_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(BUILD_DIR) $(PARSER_C) $(LEXER_C) $(SRC_DIR)/main.c $(SRC_DIR)/arvore.c -o $@

$(PARSER_C): $(SRC_DIR)/parser.y $(SRC_DIR)/arvore.h | $(BUILD_DIR)
	"$(BISON)" -d -o $@ $<

$(PARSER_H): $(PARSER_C)
	@test -f $@ || "$(BISON)" -d -o $(PARSER_C) $(SRC_DIR)/parser.y

$(LEXER_C): $(SRC_DIR)/scanner.l $(PARSER_H) | $(BUILD_DIR)
	"$(FLEX)" -o $@ $<

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

# Gera as saídas dos três exemplos.
exemplos: $(TARGET)
	@mkdir -p exemplos/saida
	./$(TARGET) exemplos/entrada/EX1_IN_funcoes-vetores.cm > exemplos/saida/EX1_OUT_funcoes-vetores.txt 2>&1
	./$(TARGET) exemplos/entrada/EX2_IN_condicoes-retorno.cm > exemplos/saida/EX2_OUT_condicoes-retorno.txt 2>&1
	@./$(TARGET) exemplos/entrada/EX3_IN_erro-sintatico.cm > exemplos/saida/EX3_OUT_erro-sintatico.txt 2>&1; status=$$?; test $$status -eq 1

clean:
	rm -f analisador analisador.exe parser.tab.c parser.tab.h lex.yy.c $(TARGET) $(PARSER_C) $(PARSER_H) $(LEXER_C)
	@rmdir $(BIN_DIR) $(BUILD_DIR) 2>/dev/null || true

.PHONY: all exemplos clean
