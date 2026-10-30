#include "lexer.h"
#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(FILE *stream, size_t *source_length) {
    size_t length = 0, capacity = 1024;
    char *text = malloc(capacity);
    if (!text) return NULL;
    int ch;
    while ((ch = fgetc(stream)) != EOF) {
        if (length == capacity) {
            size_t next = capacity * 2;
            char *memory = realloc(text, next);
            if (!memory) { free(text); return NULL; }
            text = memory;
            capacity = next;
        }
        text[length++] = (char)ch;
    }
    if (ferror(stream)) { free(text); return NULL; }
    *source_length = length;
    return text;
}

static void usage(const char *program) {
    printf("Uso: %s [--tokens | --sem-passos] <arquivo.exp | ->\n", program);
    puts("  (padrao)    mostra tokens, passos da pilha e arvore sintatica");
    puts("  --tokens    executa somente o analisador lexico (item 1a)");
    puts("  --sem-passos   omite passos, mas mostra arvore sintatica");
    puts("  -           le a expressao da entrada padrao");
}

int main(int argc, char **argv) {
    int only_tokens = 0, show_steps = 1;
    const char *path = NULL;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--ajuda") == 0 || strcmp(argv[i], "--help") == 0) {
            usage(argv[0]); return 0;
        } else if (strcmp(argv[i], "--tokens") == 0) only_tokens = 1;
        else if (strcmp(argv[i], "--sem-passos") == 0) show_steps = 0;
        else if (!path) path = argv[i];
        else { usage(argv[0]); return 2; }
    }
    if (!path) { usage(argv[0]); return 2; }

    FILE *stream = strcmp(path, "-") == 0 ? stdin : fopen(path, "rb");
    if (!stream) { perror(path); return 2; }
    size_t source_length;
    char *source = read_input(stream, &source_length);
    if (stream != stdin) fclose(stream);
    if (!source) { fputs("Erro ao ler o arquivo.\n", stderr); return 2; }

    char error[256] = {0};
    TokenList tokens;
    if (!tokenize(source, source_length, &tokens, error, sizeof(error))) {
        printf("%s\nResultado: EXPRESSAO INVALIDA.\n", error);
        free(source);
        return 1;
    }
    free(source);
    print_tokens(&tokens);
    int ok = only_tokens || parse(&tokens, show_steps);
    free_tokens(&tokens);
    return ok ? 0 : 1;
}
