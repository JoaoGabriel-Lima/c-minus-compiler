#include "arvore.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static No *alocar_no(const char *rotulo) {
    No *no = calloc(1, sizeof(*no));
    if (!no) { perror("Memoria insuficiente"); exit(2); }
    no->rotulo = malloc(strlen(rotulo) + 1);
    if (!no->rotulo) { perror("Memoria insuficiente"); exit(2); }
    strcpy(no->rotulo, rotulo);
    return no;
}

No *criar_no(const char *rotulo, int quantidade, ...) {
    No *pai = alocar_no(rotulo);
    No *ultimo_filho = NULL;
    va_list argumentos;
    va_start(argumentos, quantidade);
    for (int i = 0; i < quantidade; i++) {
        No *filho = va_arg(argumentos, No *);
        if (ultimo_filho == NULL) {
            pai->filho = filho;
        } else {
            ultimo_filho->irmao = filho;
        }
        ultimo_filho = filho;
    }
    va_end(argumentos);
    return pai;
}

No *criar_token(const char *tipo, const char *lexema, int linha) {
    size_t tamanho = strlen(tipo) + strlen(lexema) + 40;
    char *rotulo = malloc(tamanho);
    if (!rotulo) { perror("Memoria insuficiente"); exit(2); }
    snprintf(rotulo, tamanho, "%s: %s (linha %d)", tipo, lexema, linha);
    No *folha = alocar_no(rotulo);
    free(rotulo);
    return folha;
}

typedef struct Prefixo {
    struct Prefixo *anterior;
    int ultimo;
} Prefixo;

static void imprimir_prefixo(Prefixo *prefixo) {
    if (!prefixo) return;
    imprimir_prefixo(prefixo->anterior);
    fputs(prefixo->ultimo ? "    " : "|   ", stdout);
}

static void imprimir_no(No *no, Prefixo *prefixo, int ultimo) {
    if (!no) return;
    imprimir_prefixo(prefixo);
    printf("%s%s\n", ultimo ? "`-- " : "|-- ", no->rotulo);
    Prefixo atual = {prefixo, ultimo};
    No *filho = no->filho;
    while (filho != NULL) {
        int ultimo_filho = filho->irmao == NULL;
        imprimir_no(filho, &atual, ultimo_filho);
        filho = filho->irmao;
    }
}

void imprimir_arvore(No *raiz) {
    if (!raiz) return;
    puts(raiz->rotulo);
    No *filho = raiz->filho;
    while (filho != NULL) {
        int ultimo_filho = filho->irmao == NULL;
        imprimir_no(filho, NULL, ultimo_filho);
        filho = filho->irmao;
    }
}

void liberar_arvore(No *raiz) {
    if (!raiz) return;
    liberar_arvore(raiz->filho);
    liberar_arvore(raiz->irmao);
    free(raiz->rotulo);
    free(raiz);
}
