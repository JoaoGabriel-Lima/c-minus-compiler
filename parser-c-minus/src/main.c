#include "arvore.h"
#include "erros.h"
#include "gerador.h"
#include "semantico.h"
#include "simbolos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern FILE *yyin;
extern int erro_lexico;
extern int yyparse(void);

No *raiz_sintatica = NULL;

/* Le o arquivo inteiro para mostrar a linha do erro. */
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
    fprintf(stderr, "Uso: %s [--tipos] [--simbolos] [--sem-arvore] [--sem-mips] [-o saida.txt] <arquivo.cm>\n", programa);
    fputs("  --tipos       mostra, na arvore, o tipo calculado pelo semantico\n", stderr);
    fputs("  --simbolos    mostra a tabela de simbolos de cada escopo\n", stderr);
    fputs("  --sem-arvore  nao imprime a arvore sintatica\n", stderr);
    fputs("  --sem-mips    nao gera o codigo MIPS\n", stderr);
    fputs("  (avisos semanticos, como codigo inalcancavel, nao impedem a geracao)\n", stderr);
    fputs("  -o arquivo    arquivo MIPS de saida (padrao: <nome-do-fonte>.txt na pasta atual)\n", stderr);
}

/* Saida padrao: nome do fonte com extensao .txt */
static char *caminho_padrao(const char *fonte) {
    const char *base = fonte;
    for (const char *p = fonte; *p; p++)
        if (*p == '/' || *p == '\\') base = p + 1;
    size_t n = strlen(base);
    const char *ponto = strrchr(base, '.');
    const char *sufixo = ponto && strcmp(ponto, ".txt") == 0 ? "_mips.txt" : ".txt";
    if (ponto) n = (size_t)(ponto - base);
    char *saida = malloc(n + strlen(sufixo) + 1);
    if (!saida) { perror("Memoria insuficiente"); exit(2); }
    memcpy(saida, base, n);
    strcpy(saida + n, sufixo);
    return saida;
}

int main(int argc, char **argv) {
    int mostrar_tipos = 0, mostrar_simbolos = 0, mostrar_arvore = 1, gerar_codigo = 1;
    const char *caminho = NULL, *saida_asm = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--tipos") == 0) mostrar_tipos = 1;
        else if (strcmp(argv[i], "--simbolos") == 0) mostrar_simbolos = 1;
        else if (strcmp(argv[i], "--sem-arvore") == 0) mostrar_arvore = 0;
        else if (strcmp(argv[i], "--sem-mips") == 0) gerar_codigo = 0;
        else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) saida_asm = argv[++i];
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

    /* analise lexica e sintatica */
    int resultado = yyparse();
    fclose(yyin);
    if ((resultado != 0 || erro_lexico) && erros_total() == 0)
        erro_registrar(ERR_SINTATICO, 0, 0, "falha na analise sintatica");

    /* analise semantica */
    if (erros_total() == 0 && raiz_sintatica)
        analisar_semantica(raiz_sintatica, mostrar_simbolos);

    int codigo_valido = erros_total() == 0;
    if (codigo_valido) {
        fflush(stdout);
        erros_imprimir();
        puts("Resultado: CODIGO VALIDO.");
        puts("(analises lexica, sintatica e semantica sem erros)");
        if (mostrar_arvore) {
            puts("\n=== ARVORE SINTATICA ===");
            if (mostrar_tipos) imprimir_arvore_tipada(raiz_sintatica);
            else               imprimir_arvore(raiz_sintatica);
        }
    } else {
        fflush(stdout);
        erros_imprimir();
        puts("Resultado: CODIGO INVALIDO.");
    }

    /* geracao de codigo MIPS */
    if (codigo_valido && gerar_codigo) {
        char *padrao = saida_asm ? NULL : caminho_padrao(caminho);
        const char *destino = saida_asm ? saida_asm : padrao;
        FILE *asmf = fopen(destino, "w");
        if (!asmf) {
            perror(destino);
            codigo_valido = 0;
        } else {
            if (gerar_mips(raiz_sintatica, asmf) != 0) {
                fprintf(stderr, "%s: erro ao gravar o codigo MIPS\n", destino);
                codigo_valido = 0;
            } else {
                printf("\nCodigo MIPS gerado em: %s\n", destino);
            }
            fclose(asmf);
        }
        free(padrao);
    }

    liberar_arvore(raiz_sintatica);
    tab_liberar();
    erros_liberar();
    free(fonte);
    return codigo_valido ? 0 : 1;
}
