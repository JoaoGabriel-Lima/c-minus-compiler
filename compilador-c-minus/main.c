#include "arvore.h"
#include "erros.h"
#include "semantico.h"
#include "simbolos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern FILE *yyin;
extern int erro_lexico;
extern int yyparse(void);

No *raiz_sintatica = NULL;

/* NOVO: le o arquivo inteiro para o modulo de erros poder mostrar a linha com o erro. */
static char *ler_arquivo(const char *caminho) {
    FILE *f = fopen(caminho, "r");
    if (!f) return NULL;
    size_t capacidade = 4096, tamanho = 0;
    char *texto = malloc(capacidade);
    int c;
    while (texto && (c = fgetc(f)) != EOF) {
        if (tamanho + 2 > capacidade) {
            char *novo = realloc(texto, capacidade *= 2);
            if (!novo) { free(texto); texto = NULL; break; }
            texto = novo;
        }
        texto[tamanho++] = (char)c;
    }
    if (texto) texto[tamanho] = '\0';
    fclose(f);
    return texto;
}

static void uso(const char *programa) {
    fprintf(stderr, "Uso: %s [--tipos] [--simbolos] [--sem-arvore] <arquivo.cm>\n", programa);
    fputs("  --tipos       mostra, na arvore, o tipo calculado pelo semantico\n", stderr);
    fputs("  --simbolos    mostra a tabela de simbolos de cada escopo\n", stderr);
    fputs("  --sem-arvore  nao imprime a arvore sintatica\n", stderr);
}

int main(int argc, char **argv) {
    int mostrar_tipos = 0, mostrar_simbolos = 0, mostrar_arvore = 1;
    const char *caminho = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--tipos") == 0) mostrar_tipos = 1;
        else if (strcmp(argv[i], "--simbolos") == 0) mostrar_simbolos = 1;
        else if (strcmp(argv[i], "--sem-arvore") == 0) mostrar_arvore = 0;
        else if (!caminho) caminho = argv[i];
        else { uso(argv[0]); return 2; }
    }
    if (!caminho) { uso(argv[0]); return 2; }

    char *fonte = ler_arquivo(caminho);
    if (!fonte) { perror(caminho); return 2; }
    yyin = fopen(caminho, "r");
    if (!yyin) {
        perror(caminho);
        free(fonte);
        return 2;
    }
    erros_iniciar(caminho, fonte);

    /* 1) analise lexica + sintatica (o scanner e chamado pelo parser) */
    int resultado = yyparse();
    fclose(yyin);
    if ((resultado != 0 || erro_lexico) && erros_total() == 0)
        erro_registrar(ERR_SINTATICO, 0, 0, "falha na analise sintatica");

    /* 2) analise semantica: so roda se nao houve erro lexico/sintatico */
    if (erros_total() == 0 && raiz_sintatica)
        analisar_semantica(raiz_sintatica, mostrar_simbolos);

    int codigo_valido = erros_total() == 0;
    if (codigo_valido) {
        puts("Resultado: CODIGO VALIDO.");
        puts("(analises lexica, sintatica e semantica sem erros)");
        if (mostrar_arvore) {
            puts("\n=== ARVORE SINTATICA ===");
            if (mostrar_tipos) imprimir_arvore_tipada(raiz_sintatica);
            else               imprimir_arvore(raiz_sintatica);
        }
    } else {
        erros_imprimir();                       /* erros em stderr, ja formatados */
        puts("Resultado: CODIGO INVALIDO.");
    }

    /* 3) a geracao de codigo MIPS entra aqui (proxima etapa) */

    liberar_arvore(raiz_sintatica);
    tab_liberar();
    erros_liberar();
    free(fonte);
    return codigo_valido ? 0 : 1;
}
