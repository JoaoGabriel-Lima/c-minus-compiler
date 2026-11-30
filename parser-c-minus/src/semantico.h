#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "arvore.h"

/* Percorre a arvore sintatica do Bison (raiz "program"), preenche tipo e
   simbolo nos nos e registra os erros semanticos no modulo de erros.
   Retorna o numero de erros semanticos encontrados. */
int analisar_semantica(No *raiz, int imprimir_escopos);

#endif
