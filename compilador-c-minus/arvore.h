#ifndef ARVORE_H
#define ARVORE_H

/* Tipos da linguagem C-. T_VETOR = vetor de int (int[]).
   T_NENHUM = ainda nao calculado; T_ERRO = expressao com erro ja reportado. */
typedef enum { T_NENHUM, T_ERRO, T_INT, T_VOID, T_VETOR } Tipo;

struct Simbolo; /* definido em simbolos.h */

typedef struct No {
    char *rotulo;           /* (ja existia) nome do nao-terminal ou "TIPO: lexema (linha N)" */
    struct No *filho;       /* (ja existia) */
    struct No *irmao;       /* (ja existia) */

    /* --- campos NOVOS (todos zerados por padrao pelo calloc) --- */
    char *tipo_token;       /* so folhas: "ID", "NUM", "INT", "ABRE_PARENTESE"... */
    char *lexema;           /* so folhas: texto do token (ex.: "soma")            */
    int linha, coluna;      /* so folhas: posicao do token no codigo-fonte        */
    Tipo tipo;              /* preenchido pelo semantico nas expressoes           */
    struct Simbolo *simbolo;/* preenchido pelo semantico (declaracao do nome)     */
} No;

No *criar_no(const char *rotulo, int quantidade, ...);
/* MUDOU: recebe tambem a coluna (o rotulo gerado continua o mesmo de antes). */
No *criar_token(const char *tipo, const char *lexema, int linha, int coluna);
void imprimir_arvore(No *raiz);
/* NOVO: igual a imprimir_arvore, mas mostra o tipo calculado pelo semantico. */
void imprimir_arvore_tipada(No *raiz);
void liberar_arvore(No *raiz);

#endif
