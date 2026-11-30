#ifndef ARVORE_H
#define ARVORE_H

/* T_VETOR representa int[]; T_ERRO marca uma expressao com erro. */
typedef enum { T_NENHUM, T_ERRO, T_INT, T_VOID, T_VETOR } Tipo;

struct Simbolo;

typedef struct No {
    char *rotulo;
    struct No *filho;
    struct No *irmao;

    /* folhas */
    char *tipo_token;
    char *lexema;
    int linha, coluna;

    /* preenchidos pela analise semantica */
    Tipo tipo;
    struct Simbolo *simbolo;
    int eh_constante;
    int valor;
} No;

No *criar_no(const char *rotulo, int quantidade, ...);
No *criar_token(const char *tipo, const char *lexema, int linha, int coluna);
void imprimir_arvore(No *raiz);
void imprimir_arvore_tipada(No *raiz);
void liberar_arvore(No *raiz);

#endif
