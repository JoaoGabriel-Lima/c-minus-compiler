#include "simbolos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Escopo {
    Simbolo *primeiro, *ultimo;
    struct Escopo *pai;
    int nivel;
    char *rotulo;
} Escopo;

static char *copiar_texto(const char *s) {   /* strdup nao existe em -std=c11 estrito */
    size_t n = strlen(s) + 1;
    char *c = malloc(n);
    if (!c) { perror("Memoria insuficiente"); exit(2); }
    memcpy(c, s, n);
    return c;
}

static const char *tipo_nome(Tipo t) {
    switch (t) {
        case T_INT:   return "int";
        case T_VOID:  return "void";
        case T_VETOR: return "int[]";
        case T_ERRO:  return "erro";
        default:      return "?";
    }
}

static Escopo *atual;
static Simbolo *todos;
static int imprimir;

void tab_iniciar(int imprimir_escopos) {
    atual = NULL;
    imprimir = imprimir_escopos;
    tab_entrar("global");
}

void tab_entrar(const char *rotulo) {
    Escopo *e = calloc(1, sizeof(*e));
    if (!e) { perror("Memoria insuficiente"); exit(2); }
    e->pai = atual;
    e->nivel = atual ? atual->nivel + 1 : 0;
    e->rotulo = copiar_texto(rotulo);
    atual = e;
}

static const char *nome_cat(Categoria c) {
    switch (c) {
        case CAT_VAR:         return "variavel";
        case CAT_VETOR:       return "vetor";
        case CAT_PARAM:       return "parametro";
        case CAT_PARAM_VETOR: return "parametro-vetor";
        default:              return "funcao";
    }
}

static void imprimir_escopo(const Escopo *e) {
    if (!e->primeiro && strcmp(e->rotulo, "bloco") == 0) return;  /* bloco sem declaracoes */
    printf("Escopo %d (%s)\n", e->nivel, e->rotulo);
    if (!e->primeiro) { puts("  (vazio)\n"); return; }
    printf("  %-14s %-16s %-7s %s\n", "nome", "categoria", "tipo", "detalhe");
    for (const Simbolo *s = e->primeiro; s; s = s->prox_escopo) {
        char detalhe[128] = "";
        if (s->cat == CAT_FUNCAO) {
            size_t n = 0;
            n += snprintf(detalhe + n, sizeof detalhe - n, "(");
            for (int i = 0; i < s->nparams; i++)
                n += snprintf(detalhe + n, sizeof detalhe - n, "%s%s", i ? ", " : "", tipo_nome(s->tparams[i]));
            n += snprintf(detalhe + n, sizeof detalhe - n, ")%s", s->linha == 0 ? " predefinida" : "");
        } else if (s->cat == CAT_VETOR) {
            snprintf(detalhe, sizeof detalhe, "tamanho %d", s->tamanho);
        }
        printf("  %-14s %-16s %-7s %s\n", s->nome, nome_cat(s->cat), tipo_nome(s->tipo), detalhe);
    }
    putchar('\n');
}

void tab_sair(void) {
    Escopo *e = atual;
    if (!e) return;
    if (imprimir) imprimir_escopo(e);
    atual = e->pai;
    free(e->rotulo);
    free(e);
}

Simbolo *tab_buscar_local(const char *nome) {
    if (!atual) return NULL;
    for (Simbolo *s = atual->primeiro; s; s = s->prox_escopo)
        if (strcmp(s->nome, nome) == 0) return s;
    return NULL;
}

Simbolo *tab_buscar(const char *nome) {
    for (Escopo *e = atual; e; e = e->pai)
        for (Simbolo *s = e->primeiro; s; s = s->prox_escopo)
            if (strcmp(s->nome, nome) == 0) return s;
    return NULL;
}

Simbolo *tab_inserir(const char *nome, Categoria cat, Tipo tipo, int linha, int coluna) {
    Simbolo *s = calloc(1, sizeof(*s));
    if (!s) { perror("Memoria insuficiente"); exit(2); }
    s->nome = copiar_texto(nome);
    s->cat = cat; s->tipo = tipo; s->linha = linha; s->coluna = coluna;
    s->nivel = atual->nivel;
    if (atual->ultimo) atual->ultimo->prox_escopo = s; else atual->primeiro = s;
    atual->ultimo = s;
    s->prox_todos = todos;
    todos = s;
    return s;
}

void tab_liberar(void) {
    while (atual) tab_sair();
    while (todos) {
        Simbolo *p = todos->prox_todos;
        free(todos->nome);
        free(todos->tparams);
        free(todos);
        todos = p;
    }
}
