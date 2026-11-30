#ifndef GERADOR_H
#define GERADOR_H

#include "arvore.h"
#include <stdio.h>

/* Retorna 0 em caso de sucesso. */
int gerar_mips(No *raiz, FILE *saida);

#endif
