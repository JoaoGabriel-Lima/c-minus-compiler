#ifndef SIMBOLOS_H
#define SIMBOLOS_H

#include "arvore.h"

typedef enum { CAT_VAR, CAT_VETOR, CAT_PARAM, CAT_PARAM_VETOR, CAT_FUNCAO } Categoria;

typedef struct Simbolo {
    char *nome;
    Categoria cat;
    Tipo tipo;            /* tipo da variavel ou tipo de retorno da funcao */
    int linha, coluna;    /* posicao da declaracao (linha 0 = predefinida)   */
    int tamanho;          /* vetores                                        */
    int nparams;          /* funcoes                                        */
    Tipo *tparams;        /* funcoes: T_INT ou T_VETOR por parametro        */
    int nivel;            /* 0 = global                                     */
    int offset;           /* deslocamento em relacao ao $fp (gerador MIPS)   */
    struct Simbolo *prox_escopo;  /* lista do escopo (ordem de declaracao)  */
    struct Simbolo *prox_todos;   /* lista de todos (dona da memoria)       */
} Simbolo;

void tab_iniciar(int imprimir_escopos);
void tab_entrar(const char *rotulo);
void tab_sair(void);
Simbolo *tab_inserir(const char *nome, Categoria cat, Tipo tipo, int linha, int coluna);
Simbolo *tab_buscar_local(const char *nome);   /* so no escopo atual       */
Simbolo *tab_buscar(const char *nome);         /* do mais interno ao global */
void tab_liberar(void);                        /* libera todos os simbolos  */

#endif
