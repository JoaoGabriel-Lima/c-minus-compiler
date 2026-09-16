CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare

scanner: lex.yy.c
	$(CC) $(CFLAGS) lex.yy.c -o scanner

lex.yy.c: scanner.l
	flex scanner.l

clean:
	rm -f scanner lex.yy.c

.PHONY: clean test
