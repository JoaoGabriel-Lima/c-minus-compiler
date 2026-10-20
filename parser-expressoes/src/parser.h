#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

/* Retorna 1 se a entrada for aceita e 0 em erro sintatico. */
int parse(const TokenList *tokens, int show_steps);

#endif
