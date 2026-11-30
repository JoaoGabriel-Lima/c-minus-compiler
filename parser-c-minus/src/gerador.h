#ifndef GERADOR_H
#define GERADOR_H

#include "arvore.h"
#include <stdio.h>

/* Gera codigo assembly MIPS32 (para MARS/SPIM) a partir da arvore ja
   validada pelo semantico (tipos e simbolos preenchidos).
   Retorna 0 em caso de sucesso. */
int gerar_mips(No *raiz, FILE *saida);

#endif
