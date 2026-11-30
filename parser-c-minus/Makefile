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

# Gera as saídas dos exemplos (EX1-EX3: parser; EX4-EX12: semantico, erros e codigo MIPS).
exemplos: $(TARGET)
	@mkdir -p exemplos/saida
	./$(TARGET) -o exemplos/saida/EX1_OUT_funcoes-vetores.asm exemplos/entrada/EX1_IN_funcoes-vetores.cm > exemplos/saida/EX1_OUT_funcoes-vetores.txt 2>&1
	./$(TARGET) -o exemplos/saida/EX2_OUT_condicoes-retorno.asm exemplos/entrada/EX2_IN_condicoes-retorno.cm > exemplos/saida/EX2_OUT_condicoes-retorno.txt 2>&1
	@./$(TARGET) exemplos/entrada/EX3_IN_erro-sintatico.cm > exemplos/saida/EX3_OUT_erro-sintatico.txt 2>&1; status=$$?; test $$status -eq 1
	./$(TARGET) -o exemplos/saida/EX4_OUT_vetores-escopos.asm exemplos/entrada/EX4_IN_vetores-escopos.cm > exemplos/saida/EX4_OUT_vetores-escopos.txt 2>&1
	./$(TARGET) -o exemplos/saida/EX5_OUT_fatorial-recursivo.asm exemplos/entrada/EX5_IN_fatorial-recursivo.cm > exemplos/saida/EX5_OUT_fatorial-recursivo.txt 2>&1
	@./$(TARGET) exemplos/entrada/EX6_IN_erro-lexico.cm > exemplos/saida/EX6_OUT_erro-lexico.txt 2>&1; status=$$?; test $$status -eq 1
	@./$(TARGET) exemplos/entrada/EX7_IN_erros-semanticos.cm > exemplos/saida/EX7_OUT_erros-semanticos.txt 2>&1; status=$$?; test $$status -eq 1
	@./$(TARGET) exemplos/entrada/EX8_IN_erros-declaracao-chamadas.cm > exemplos/saida/EX8_OUT_erros-declaracao-chamadas.txt 2>&1; status=$$?; test $$status -eq 1
	@./$(TARGET) exemplos/entrada/EX9_IN_sem-main.cm > exemplos/saida/EX9_OUT_sem-main.txt 2>&1; status=$$?; test $$status -eq 1
	./$(TARGET) -o exemplos/saida/EX10_OUT_fibonacci.asm exemplos/entrada/EX10_IN_fibonacci.cm > exemplos/saida/EX10_OUT_fibonacci.txt 2>&1
	./$(TARGET) -o exemplos/saida/EX11_OUT_ordenacao-vetor.asm exemplos/entrada/EX11_IN_ordenacao-vetor.cm > exemplos/saida/EX11_OUT_ordenacao-vetor.txt 2>&1
	./$(TARGET) -o exemplos/saida/EX12_OUT_operadores.asm exemplos/entrada/EX12_IN_operadores.cm > exemplos/saida/EX12_OUT_operadores.txt 2>&1

# Autoverificacao do codigo MIPS (usa um simulador minimo em Python; testar no MARS). // verificar 
teste-mips: $(TARGET)
	@sh testes/rodar_mips.sh $(TARGET)

clean:
	rm -f analisador analisador.exe parser.tab.c parser.tab.h lex.yy.c $(TARGET) $(PARSER_C) $(PARSER_H) $(LEXER_C)
	@rmdir $(BIN_DIR) $(BUILD_DIR) 2>/dev/null || true

.PHONY: all exemplos teste-mips clean