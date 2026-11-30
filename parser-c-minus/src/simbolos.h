#ifndef SIMBOLOS_H
#define SIMBOLOS_H

#include "arvore.h"

typedef enum { CAT_VAR, CAT_VETOR, CAT_PARAM, CAT_PARAM_VETOR, CAT_FUNCAO } Categoria;

typedef struct Simbolo {
    char *nome;
    Categoria cat;
    Tipo tipo;            /* na funcao, tipo de retorno */
    int linha, coluna;    /* linha 0 = funcao predefinida */
    int tamanho;
    int nparams;
    Tipo *tparams;
    int nivel;            /* 0 = global */
    int offset;           /* posicao em relacao ao $fp */
    struct Simbolo *prox_escopo;
    struct Simbolo *prox_todos;
} Simbolo;

void tab_iniciar(int imprimir_escopos);
void tab_entrar(const char *rotulo);
void tab_sair(void);
Simbolo *tab_inserir(const char *nome, Categoria cat, Tipo tipo, int linha, int coluna);
Simbolo *tab_buscar_local(const char *nome);
Simbolo *tab_buscar(const char *nome);
void tab_liberar(void);

#endif
