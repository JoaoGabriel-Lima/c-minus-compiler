#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

typedef enum {
    TOK_NUM, TOK_LPAREN, TOK_RPAREN, TOK_PLUS, TOK_MINUS,
    TOK_STAR, TOK_SLASH, TOK_POWER, TOK_END, TOK_COUNT
} TokenType;

typedef struct {
    TokenType type;
    char *lexeme;
    size_t line;
    size_t column;
} Token;

typedef struct {
    Token *items;
    size_t count;
    size_t capacity;
} TokenList;

/* Retorna 1 no sucesso e 0 em erro (a mensagem fica em error). */
int tokenize(const char *source, size_t source_length, TokenList *tokens,
             char *error, size_t error_size);
void free_tokens(TokenList *tokens);
const char *token_name(TokenType type);
void print_tokens(const TokenList *tokens);

#endif
