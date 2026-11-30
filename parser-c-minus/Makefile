CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare -O2
BISON ?= bison
FLEX ?= flex

SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/arvore.c $(SRC_DIR)/erros.c $(SRC_DIR)/simbolos.c $(SRC_DIR)/semantico.c $(SRC_DIR)/gerador.c
HEADERS = $(SRC_DIR)/arvore.h $(SRC_DIR)/erros.h $(SRC_DIR)/simbolos.h $(SRC_DIR)/semantico.h $(SRC_DIR)/gerador.h
BUILD_DIR = build
BIN_DIR = bin
EXEEXT = $(if $(filter Windows_NT,$(OS)),.exe,)
TARGET = $(BIN_DIR)/analisador$(EXEEXT)
PARSER_C = $(BUILD_DIR)/parser.tab.c
PARSER_H = $(BUILD_DIR)/parser.tab.h
LEXER_C = $(BUILD_DIR)/lex.yy.c

all: $(TARGET)

$(TARGET): $(PARSER_C) $(LEXER_C) $(SOURCES) $(HEADERS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(BUILD_DIR) $(PARSER_C) $(LEXER_C) $(SOURCES) -o $@

$(PARSER_C): $(SRC_DIR)/parser.y $(SRC_DIR)/arvore.h $(SRC_DIR)/erros.h | $(BUILD_DIR)
	"$(BISON)" -d -o $@ $<

$(PARSER_H): $(PARSER_C)
	@test -f $@ || "$(BISON)" -d -o $(PARSER_C) $(SRC_DIR)/parser.y

$(LEXER_C): $(SRC_DIR)/scanner.l $(PARSER_H) $(SRC_DIR)/erros.h | $(BUILD_DIR)
	"$(FLEX)" -o $@ $<

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

# Gera EXn_OUT_*.txt (saida do compilador) e EXn_MIPS_*.txt (codigo MIPS)
exemplos: $(TARGET)
	@mkdir -p exemplos/saida
	@for entrada in exemplos/entrada/*.cm; do \
	    nome=$$(basename "$$entrada" .cm); \
	    saida="exemplos/saida/$$(echo "$$nome" | sed 's/_IN_/_OUT_/').txt"; \
	    mips="exemplos/saida/$$(echo "$$nome" | sed 's/_IN_/_MIPS_/').txt"; \
	    ./$(TARGET) -o "$$mips" "$$entrada" > "$$saida" 2>&1; status=$$?; \
	    if [ $$status -eq 0 ]; then echo "VALIDO    $$entrada -> $$mips"; \
	    elif [ $$status -eq 1 ]; then echo "INVALIDO  $$entrada (erros em $$saida)"; \
	    else echo "FALHOU    $$entrada (codigo $$status)"; exit 1; fi; \
	done

# Executa o MIPS gerado e compara com a saida esperada
teste-mips: $(TARGET)
	@sh testes/mips/rodar_mips.sh $(TARGET)

clean:
	rm -f analisador analisador.exe parser.tab.c parser.tab.h lex.yy.c $(TARGET) $(PARSER_C) $(PARSER_H) $(LEXER_C)
	@rmdir $(BIN_DIR) $(BUILD_DIR) 2>/dev/null || true

.PHONY: all exemplos teste-mips clean