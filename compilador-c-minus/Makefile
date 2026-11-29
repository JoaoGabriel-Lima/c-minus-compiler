CC     = gcc
CFLAGS = -Wall -Wextra -g
OBJS   = parser.tab.o lex.yy.o arvore.o erros.o simbolos.o semantico.o main.o

cminus: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

lex.yy.c: scanner.l parser.tab.h
	flex scanner.l

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

lex.yy.o: lex.yy.c parser.tab.h arvore.h erros.h
parser.tab.o: parser.tab.c arvore.h erros.h
main.o: main.c arvore.h erros.h semantico.h simbolos.h
semantico.o: semantico.c semantico.h arvore.h erros.h simbolos.h

test: cminus
	@sh testes/rodar.sh

clean:
	rm -f cminus *.o parser.tab.c parser.tab.h lex.yy.c
