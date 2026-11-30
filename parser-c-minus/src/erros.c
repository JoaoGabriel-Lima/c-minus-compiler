#include "erros.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copiar_texto(const char *s) {
    size_t n = strlen(s) + 1;
    char *c = malloc(n);
    if (!c) { perror("Memoria insuficiente"); exit(2); }
    memcpy(c, s, n);
    return c;
}

typedef struct {
    TipoErro tipo;
    int linha, coluna;
    int ordem;
    char *mensagem;
} Registro;

static Registro *lista;
static int total, capacidade;
static const char *arquivo_atual = "";
static const char *fonte_atual = "";

void erros_iniciar(const char *arquivo, const char *fonte) {
    erros_liberar();
    arquivo_atual = arquivo;
    fonte_atual = fonte ? fonte : "";
}

void erro_registrar(TipoErro tipo, int linha, int coluna, const char *fmt, ...) {
    if (total == capacidade) {
        capacidade = capacidade ? capacidade * 2 : 16;
        lista = realloc(lista, capacidade * sizeof(*lista));
        if (!lista) { perror("Memoria insuficiente"); exit(2); }
    }
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    Registro *r = &lista[total];
    r->tipo = tipo; r->linha = linha; r->coluna = coluna; r->ordem = total;
    r->mensagem = copiar_texto(buf);
    total++;
}

int erros_total(void) {
    int n = 0;
    for (int i = 0; i < total; i++) if (lista[i].tipo != AVISO_SEMANTICO) n++;
    return n;
}

int erros_do_tipo(TipoErro tipo) {
    int n = 0;
    for (int i = 0; i < total; i++) if (lista[i].tipo == tipo) n++;
    return n;
}

static const char *nome_tipo(TipoErro t) {
    switch (t) {
        case ERR_LEXICO:    return "lexico";
        case ERR_SINTATICO: return "sintatico";
        default:            return "semantico";
    }
}

/* Ordena por fase, linha e coluna. */
static int comparar(const void *a, const void *b) {
    const Registro *x = a, *y = b;
    if (x->tipo != y->tipo) return x->tipo - y->tipo;
    if (x->linha != y->linha) return x->linha - y->linha;
    if (x->coluna != y->coluna) return x->coluna - y->coluna;
    return x->ordem - y->ordem;
}

/* Devolve o inicio da linha n e seu tamanho. */
static const char *buscar_linha(int n, size_t *tamanho) {
    const char *p = fonte_atual;
    for (int i = 1; i < n; i++) {
        p = strchr(p, '\n');
        if (!p) return NULL;
        p++;
    }
    size_t len = strcspn(p, "\n");
    if (len > 0 && p[len - 1] == '\r') len--;
    *tamanho = len;
    return p;
}

static void imprimir_trecho(const Registro *r) {
    size_t len;
    const char *texto = buscar_linha(r->linha, &len);
    if (!texto) return;
    fprintf(stderr, " %4d | %.*s\n", r->linha, (int)len, texto);
    fprintf(stderr, "      | ");
    for (int i = 1; i < r->coluna; i++)
        fputc((size_t)(i - 1) < len && texto[i - 1] == '\t' ? '\t' : ' ', stderr);
    fputs("^\n", stderr);
}

void erros_imprimir(void) {
    if (!total) return;
    qsort(lista, total, sizeof(*lista), comparar);
    for (int i = 0; i < total; i++) {
        const Registro *r = &lista[i];
        const char *gravidade = r->tipo == AVISO_SEMANTICO ? "aviso" : "erro";
        if (r->linha > 0)
            fprintf(stderr, "%s:%d:%d: %s %s: %s\n", arquivo_atual, r->linha,
                    r->coluna, gravidade, nome_tipo(r->tipo), r->mensagem);
        else
            fprintf(stderr, "%s: %s %s: %s\n", arquivo_atual, gravidade,
                    nome_tipo(r->tipo), r->mensagem);
        if (r->linha > 0) imprimir_trecho(r);
        fputc('\n', stderr);
    }
    int l = erros_do_tipo(ERR_LEXICO), s = erros_do_tipo(ERR_SINTATICO),
        m = erros_do_tipo(ERR_SEMANTICO), a = erros_do_tipo(AVISO_SEMANTICO);
    int erros = erros_total();
    if (!erros) {
        fprintf(stderr, "%d aviso(s) semantico(s); a compilacao continua.\n", a);
        return;
    }
    fprintf(stderr, "Compilacao interrompida: %d erro(s)", erros);
    const char *sep = " (";
    if (l) { fprintf(stderr, "%s%d lexico(s)", sep, l); sep = ", "; }
    if (s) { fprintf(stderr, "%s%d sintatico(s)", sep, s); sep = ", "; }
    if (m) { fprintf(stderr, "%s%d semantico(s)", sep, m); sep = ", "; }
    fputs(")", stderr);
    if (a) fprintf(stderr, " e %d aviso(s)", a);
    fputs(".\n", stderr);
}

void erros_liberar(void) {
    for (int i = 0; i < total; i++) free(lista[i].mensagem);
    free(lista);
    lista = NULL;
    total = capacidade = 0;
}
