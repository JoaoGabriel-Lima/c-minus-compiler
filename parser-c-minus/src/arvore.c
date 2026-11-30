#include "arvore.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copiar(const char *texto) {
    char *copia = malloc(strlen(texto) + 1);
    if (!copia) { perror("Memoria insuficiente"); exit(2); }
    strcpy(copia, texto);
    return copia;
}

static No *alocar_no(const char *rotulo) {
    No *no = calloc(1, sizeof(*no));
    if (!no) { perror("Memoria insuficiente"); exit(2); }
    no->rotulo = copiar(rotulo);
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

No *criar_token(const char *tipo, const char *lexema, int linha, int coluna) {
    size_t tamanho = strlen(tipo) + strlen(lexema) + 40;
    char *rotulo = malloc(tamanho);
    if (!rotulo) { perror("Memoria insuficiente"); exit(2); }
    snprintf(rotulo, tamanho, "%s: %s (linha %d)", tipo, lexema, linha);
    No *folha = alocar_no(rotulo);
    free(rotulo);
    /* campos novos: o semantico le estes em vez de interpretar o rotulo */
    folha->tipo_token = copiar(tipo);
    folha->lexema = copiar(lexema);
    folha->linha = linha;
    folha->coluna = coluna;
    return folha;
}

typedef struct Prefixo {
    struct Prefixo *anterior;
    int ultimo;
} Prefixo;

static int mostrar_tipos = 0;

static const char *nome_tipo(Tipo t) {
    switch (t) {
        case T_INT:   return "int";
        case T_VOID:  return "void";
        case T_VETOR: return "int[]";
        case T_ERRO:  return "erro";
        default:      return NULL;
    }
}

static void imprimir_prefixo(Prefixo *prefixo) {
    if (!prefixo) return;
    imprimir_prefixo(prefixo->anterior);
    fputs(prefixo->ultimo ? "    " : "|   ", stdout);
}

static void imprimir_rotulo(No *no) {
    fputs(no->rotulo, stdout);
    const char *t = mostrar_tipos ? nome_tipo(no->tipo) : NULL;
    if (t) printf("  [tipo: %s]", t);
}

static void imprimir_no(No *no, Prefixo *prefixo, int ultimo) {
    if (!no) return;
    imprimir_prefixo(prefixo);
    fputs(ultimo ? "`-- " : "|-- ", stdout);
    imprimir_rotulo(no);
    putchar('\n');
    Prefixo atual = {prefixo, ultimo};
    No *filho = no->filho;
    while (filho != NULL) {
        int ultimo_filho = filho->irmao == NULL;
        imprimir_no(filho, &atual, ultimo_filho);
        filho = filho->irmao;
    }
}

static void imprimir_raiz(No *raiz) {
    if (!raiz) return;
    imprimir_rotulo(raiz);
    putchar('\n');
    No *filho = raiz->filho;
    while (filho != NULL) {
        int ultimo_filho = filho->irmao == NULL;
        imprimir_no(filho, NULL, ultimo_filho);
        filho = filho->irmao;
    }
}

void imprimir_arvore(No *raiz) {
    mostrar_tipos = 0;
    imprimir_raiz(raiz);
}

void imprimir_arvore_tipada(No *raiz) {
    mostrar_tipos = 1;
    imprimir_raiz(raiz);
    mostrar_tipos = 0;
}

void liberar_arvore(No *raiz) {
    if (!raiz) return;
    liberar_arvore(raiz->filho);
    liberar_arvore(raiz->irmao);
    free(raiz->rotulo);
    free(raiz->tipo_token);
    free(raiz->lexema);
    free(raiz);
}
