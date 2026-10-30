#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copy_text(const char *source, size_t count) {
    char *copy = malloc(count + 1);
    if (!copy) return NULL;
    memcpy(copy, source, count);
    copy[count] = '\0';
    return copy;
}

static int append_token(TokenList *list, TokenType type, const char *begin,
                        size_t length, size_t line, size_t column) {
    if (list->count == list->capacity) {
        size_t next = list->capacity ? list->capacity * 2 : 32;
        Token *memory = realloc(list->items, next * sizeof(*memory));
        if (!memory) return 0;
        list->items = memory;
        list->capacity = next;
    }
    char *text = copy_text(begin, length);
    if (!text) return 0;
    list->items[list->count++] = (Token){type, text, line, column};
    return 1;
}

const char *token_name(TokenType type) {
    static const char *names[] = {
        "num", "(", ")", "+", "-", "*", "/", "^", "$"
    };
    return type >= 0 && type < TOK_COUNT ? names[type] : "?";
}

void free_tokens(TokenList *tokens) {
    for (size_t i = 0; i < tokens->count; ++i) free(tokens->items[i].lexeme);
    free(tokens->items);
    *tokens = (TokenList){0};
}

int tokenize(const char *source, size_t source_length, TokenList *tokens,
             char *error, size_t error_size) {
    size_t i = 0, line = 1, column = 1;
    *tokens = (TokenList){0};
    while (i < source_length) {
        unsigned char ch = (unsigned char)source[i];
        if (isspace(ch)) {
            if (ch == '\n') {
                ++line;
                column = 1;
            } else {
                ++column;
            }
            ++i;
            continue;
        }

        size_t start = i, start_column = column;
        TokenType type;
        if (isdigit(ch)) {
            /* num = digitos+ ('.' digitos+)? */
            while (i < source_length && isdigit((unsigned char)source[i])) {
                ++i;
            }
            if (i + 1 < source_length && source[i] == '.' &&
                isdigit((unsigned char)source[i + 1])) {
                ++i;
                while (i < source_length && isdigit((unsigned char)source[i])) {
                    ++i;
                }
            }
            type = TOK_NUM;
        } else {
            switch (ch) {
                case '(': type = TOK_LPAREN; break;
                case ')': type = TOK_RPAREN; break;
                case '+': type = TOK_PLUS; break;
                case '-': type = TOK_MINUS; break;
                case '*': type = TOK_STAR; break;
                case '/': type = TOK_SLASH; break;
                case '^': type = TOK_POWER; break;
                default:
                    if (ch >= 32 && ch < 127)
                        snprintf(error, error_size,
                                 "Erro lexico na linha %zu, coluna %zu: caractere '%c' invalido.",
                                 line, column, ch);
                    else
                        snprintf(error, error_size,
                                 "Erro lexico na linha %zu, coluna %zu: caractere 0x%02X invalido.",
                                 line, column, ch);
                    free_tokens(tokens);
                    return 0;
            }
            ++i;
        }
        column += i - start;
        if (!append_token(tokens, type, source + start, i - start, line, start_column)) {
            snprintf(error, error_size, "Erro de memoria durante a analise lexica.");
            free_tokens(tokens);
            return 0;
        }
    }
    if (!append_token(tokens, TOK_END, "$", 1, line, column)) {
        snprintf(error, error_size, "Erro de memoria durante a analise lexica.");
        free_tokens(tokens);
        return 0;
    }
    return 1;
}

void print_tokens(const TokenList *tokens) {
    puts("=== ANALISE LEXICA (item 1a) ===");
    puts("Linha:coluna  Token     Lexema");
    for (size_t i = 0; i < tokens->count; ++i) {
        const Token *t = &tokens->items[i];
        printf("%5zu:%-6zu %-9s %s\n", t->line, t->column,
               token_name(t->type), t->lexeme);
    }
    putchar('\n');
}
