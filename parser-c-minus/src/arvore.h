#ifndef ARVORE_H
#define ARVORE_H

typedef struct No {
    char *rotulo;
    struct No *filho;
    struct No *irmao;
} No;

No *criar_no(const char *rotulo, int quantidade, ...);
No *criar_token(const char *tipo, const char *lexema, int linha);
void imprimir_arvore(No *raiz);
void liberar_arvore(No *raiz);

#endif
