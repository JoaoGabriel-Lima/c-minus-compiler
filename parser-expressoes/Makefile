CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC = src/main.c src/lexer.c src/parser.c
OBJ = $(SRC:.c=.o)

all: analisador

analisador: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): src/lexer.h
src/main.o src/parser.o: src/parser.h

clean:
	rm -f analisador analisador.exe $(OBJ)

.PHONY: all clean
