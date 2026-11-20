#include "arvore.h"

#include <stdio.h>

extern FILE *yyin;
extern int erro_lexico;
extern int yyparse(void);

No *raiz_sintatica = NULL;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo.cm>\n", argv[0]);
        return 2;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror(argv[1]);
        return 2;
    }

    int resultado = yyparse();
    fclose(yyin);

    int codigo_valido = resultado == 0 && erro_lexico == 0;
    if (codigo_valido) {
        puts("Resultado: CODIGO VALIDO.");
        puts("\n=== ARVORE SINTATICA ===");
        imprimir_arvore(raiz_sintatica);
    } else {
        puts("Resultado: CODIGO INVALIDO.");
    }
    liberar_arvore(raiz_sintatica);
    return codigo_valido ? 0 : 1;
}
