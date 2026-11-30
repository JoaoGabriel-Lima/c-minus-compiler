/* Analise semantica sobre a arvore gerada pelo Bison. */
#include "semantico.h"

#include "erros.h"
#include "simbolos.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* utilitarios sobre a arvore */

static int eh(const No *n, const char *regra) {
    return n && !n->tipo_token && strcmp(n->rotulo, regra) == 0;
}
static int eh_token(const No *n, const char *tipo) {
    return n && n->tipo_token && strcmp(n->tipo_token, tipo) == 0;
}
static int nfilhos(const No *n) {
    int c = 0;
    for (const No *f = n->filho; f; f = f->irmao) c++;
    return c;
}
static No *filho(const No *n, int i) {
    for (No *f = n->filho; f; f = f->irmao)
        if (i-- == 0) return f;
    return NULL;
}
/* primeiro token do no, usado para a posicao do erro */
static const No *primeiro_token(const No *n) {
    while (n && !n->tipo_token) n = n->filho;
    return n;
}

#define ERRO_TOK(tok, ...) \
    erro_registrar(ERR_SEMANTICO, (tok)->linha, (tok)->coluna, __VA_ARGS__)
#define ERRO(no, ...) do { \
    const No *t_ = primeiro_token(no); \
    erro_registrar(ERR_SEMANTICO, t_ ? t_->linha : 0, t_ ? t_->coluna : 0, __VA_ARGS__); \
} while (0)
#define AVISO_TOK(tok, ...) \
    erro_registrar(AVISO_SEMANTICO, (tok)->linha, (tok)->coluna, __VA_ARGS__)

static void herdar_constante(No *destino, const No *origem) {
    destino->eh_constante = origem->eh_constante;
    destino->valor = origem->valor;
}
/* resultado em 32 bits, como no MIPS */
static int truncar32(long long v) {
    unsigned long long u = (unsigned long long)v & 0xFFFFFFFFull;
    return u > INT_MAX ? (int)((long long)u - 0x100000000ll) : (int)u;
}

static const char *tipo_nome(Tipo t) {
    switch (t) {
        case T_INT:   return "int";
        case T_VOID:  return "void";
        case T_VETOR: return "int[]";
        case T_ERRO:  return "erro";
        default:      return "?";
    }
}

typedef struct { No **v; int n, cap; } Lista;

static void lista_add(Lista *l, No *x) {
    if (l->n == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 8;
        l->v = realloc(l->v, l->cap * sizeof(No *));
        if (!l->v) { perror("Memoria insuficiente"); exit(2); }
    }
    l->v[l->n++] = x;
}
static void lista_liberar(Lista *l) { free(l->v); l->v = NULL; l->n = l->cap = 0; }

/* X -> X item | eps   (local-declarations, statement-list) */
static void coletar_sequencia(No *lista, Lista *saida) {
    if (nfilhos(lista) == 2) {
        coletar_sequencia(filho(lista, 0), saida);
        lista_add(saida, filho(lista, 1));
    }
}
/* X -> X , item | item   (param-list, arg-list) */
static void coletar_virgulas(No *lista, Lista *saida) {
    if (nfilhos(lista) == 3) {
        coletar_virgulas(filho(lista, 0), saida);
        lista_add(saida, filho(lista, 2));
    } else {
        lista_add(saida, filho(lista, 0));
    }
}

/* type-specifier -> int | void */
static Tipo tipo_de(const No *type_specifier) {
    return eh_token(filho(type_specifier, 0), "INT") ? T_INT : T_VOID;
}

/* estado global */

static Tipo retorno_atual;
static const char *funcao_atual;

static Tipo tipo_expr(No *e);
static void visitar_stmt(No *s);

/* declaracoes */

static void mensagem_redeclaracao(const No *id, const Simbolo *anterior) {
    if (anterior->linha == 0)
        ERRO_TOK(id, "'%s' ja foi declarado neste escopo (funcao predefinida)", id->lexema);
    else
        ERRO_TOK(id, "'%s' ja foi declarado neste escopo (declaracao anterior na linha %d)",
                 id->lexema, anterior->linha);
}

/* var-declaration -> type ID ;  |  type ID [ NUM ] ; */
static void declarar_var(No *v) {
    No *id = filho(v, 1);
    int vetor = nfilhos(v) == 6;
    Tipo t = tipo_de(filho(v, 0));
    long tamanho = 0;
    if (vetor) {
        tamanho = strtol(filho(v, 3)->lexema, NULL, 10);
        if (tamanho > INT_MAX) tamanho = INT_MAX;
    }
    if (t == T_VOID) {
        ERRO_TOK(id, "variavel '%s' nao pode ser declarada com tipo void", id->lexema);
        t = T_ERRO;
    }
    if (vetor && tamanho <= 0)
        ERRO_TOK(id, "vetor '%s' deve ter tamanho maior que zero", id->lexema);

    Simbolo *anterior = tab_buscar_local(id->lexema);
    if (anterior) { mensagem_redeclaracao(id, anterior); return; }
    Simbolo *s = tab_inserir(id->lexema, vetor ? CAT_VETOR : CAT_VAR, t, id->linha, id->coluna);
    s->tamanho = (int)tamanho;
    v->simbolo = s;
    v->tipo = t;
}

/* param -> type ID  |  type ID [ ] */
static void declarar_param(No *p) {
    No *id = filho(p, 1);
    int vetor = nfilhos(p) == 4;
    Tipo t = tipo_de(filho(p, 0));
    if (t == T_VOID) {
        ERRO_TOK(id, "parametro '%s' nao pode ser do tipo void", id->lexema);
        t = T_ERRO;
    }
    Simbolo *anterior = tab_buscar_local(id->lexema);
    if (anterior) { mensagem_redeclaracao(id, anterior); return; }
    p->simbolo = tab_inserir(id->lexema, vetor ? CAT_PARAM_VETOR : CAT_PARAM, t, id->linha, id->coluna);
    p->tipo = t;
}

/* compound-stmt -> { local-declarations statement-list } */
static void visitar_composto(No *c, int novo_escopo) {
    if (novo_escopo) tab_entrar("bloco");
    Lista locais = {0}, comandos = {0};
    coletar_sequencia(filho(c, 1), &locais);
    coletar_sequencia(filho(c, 2), &comandos);
    for (int i = 0; i < locais.n; i++) declarar_var(locais.v[i]);
    for (int i = 0; i < comandos.n; i++) visitar_stmt(comandos.v[i]);
    lista_liberar(&locais);
    lista_liberar(&comandos);
    if (novo_escopo) tab_sair();
}

/* fun-declaration -> type ID ( params ) compound-stmt */
static void visitar_funcao(No *f) {
    No *id = filho(f, 1);
    No *params = filho(f, 3);
    No *corpo = filho(f, 5);
    Tipo retorno = tipo_de(filho(f, 0));

    Lista ps = {0};
    if (eh(filho(params, 0), "param-list")) coletar_virgulas(filho(params, 0), &ps);

    Simbolo *s = NULL;
    Simbolo *anterior = tab_buscar_local(id->lexema);
    if (anterior) {
        mensagem_redeclaracao(id, anterior);
    } else {
        /* inserida antes do corpo para permitir recursao */
        s = tab_inserir(id->lexema, CAT_FUNCAO, retorno, id->linha, id->coluna);
        s->nparams = ps.n;
        s->tparams = calloc(ps.n ? ps.n : 1, sizeof(Tipo));
        for (int i = 0; i < ps.n; i++) {
            No *p = ps.v[i];
            s->tparams[i] = tipo_de(filho(p, 0)) == T_VOID ? T_ERRO
                          : (nfilhos(p) == 4 ? T_VETOR : T_INT);
        }
    }
    f->simbolo = s;
    f->tipo = retorno;

    char rotulo[160];
    snprintf(rotulo, sizeof rotulo, "funcao %s", id->lexema);
    tab_entrar(rotulo);
    for (int i = 0; i < ps.n; i++) declarar_param(ps.v[i]);
    retorno_atual = retorno;
    funcao_atual = id->lexema;
    /* parametros e locais do corpo ficam no mesmo escopo */
    visitar_composto(corpo, 0);
    funcao_atual = NULL;
    tab_sair();
    lista_liberar(&ps);
}

/* comandos */

static void exigir_condicao(const char *construcao, const No *palavra, No *cond) {
    Tipo t = tipo_expr(cond);
    if (t != T_ERRO && t != T_INT)
        ERRO_TOK(palavra, "condicao do '%s' deve ser int, mas a expressao e %s",
                 construcao, tipo_nome(t));
    else if (t == T_INT && cond->eh_constante && cond->valor == 0)
        AVISO_TOK(palavra, "condicao do '%s' e sempre falsa (0): o bloco e codigo inalcancavel",
                  construcao);
}

/* statement -> expression-stmt | compound-stmt | selection-stmt | iteration-stmt | return-stmt */
static void visitar_stmt(No *s) {
    No *c = filho(s, 0);
    if (eh(c, "compound-stmt")) {
        visitar_composto(c, 1);
    } else if (eh(c, "expression-stmt")) {
        if (nfilhos(c) == 2) tipo_expr(filho(c, 0));
    } else if (eh(c, "selection-stmt")) {
        /* if ( expression ) statement [ else statement ] */
        exigir_condicao("if", filho(c, 0), filho(c, 2));
        visitar_stmt(filho(c, 4));
        if (nfilhos(c) == 7) visitar_stmt(filho(c, 6));
    } else if (eh(c, "iteration-stmt")) {
        /* while ( expression ) statement */
        exigir_condicao("while", filho(c, 0), filho(c, 2));
        visitar_stmt(filho(c, 4));
    } else if (eh(c, "return-stmt")) {
        /* return ; | return expression ; */
        const No *palavra = filho(c, 0);
        if (nfilhos(c) == 3) {
            Tipo t = tipo_expr(filho(c, 1));
            if (retorno_atual == T_VOID)
                ERRO_TOK(palavra, "funcao void '%s' nao pode retornar um valor", funcao_atual);
            else if (t != T_ERRO && t != T_INT)
                ERRO_TOK(palavra, "return em '%s' deve ser int, mas a expressao e %s",
                         funcao_atual, tipo_nome(t));
        } else if (retorno_atual == T_INT) {
            ERRO_TOK(palavra, "funcao int '%s' precisa retornar um valor", funcao_atual);
        }
    }
}

/* expressoes */

/* var -> ID | ID [ expression ] */
static Tipo expr_var(No *v) {
    No *id = filho(v, 0);
    No *indice = nfilhos(v) == 4 ? filho(v, 2) : NULL;
    Tipo ti = indice ? tipo_expr(indice) : T_NENHUM;

    Simbolo *s = tab_buscar(id->lexema);
    if (!s) {
        ERRO_TOK(id, "variavel '%s' nao foi declarada", id->lexema);
        return T_ERRO;
    }
    v->simbolo = s;
    if (s->cat == CAT_FUNCAO) {
        ERRO_TOK(id, "'%s' e uma funcao e nao pode ser usada como variavel", id->lexema);
        return T_ERRO;
    }
    int eh_vetor = s->cat == CAT_VETOR || s->cat == CAT_PARAM_VETOR;
    if (indice) {
        if (!eh_vetor) {
            ERRO_TOK(id, "'%s' nao e um vetor e nao pode ser indexado", id->lexema);
            return T_ERRO;
        }
        if (ti != T_ERRO && ti != T_INT)
            ERRO(indice, "indice do vetor '%s' deve ser int, mas a expressao e %s",
                 id->lexema, tipo_nome(ti));
        return s->tipo == T_ERRO ? T_ERRO : T_INT;
    }
    return eh_vetor ? T_VETOR : s->tipo;
}

/* expression -> var = expression | simple-expression */
static Tipo expr_expression(No *e) {
    if (nfilhos(e) == 1) {
        Tipo t = tipo_expr(filho(e, 0));
        herdar_constante(e, filho(e, 0));
        return t;
    }
    No *alvo = filho(e, 0);
    const No *igual = filho(e, 1);
    Tipo ta = tipo_expr(alvo);
    Tipo tv = tipo_expr(filho(e, 2));
    if (ta == T_ERRO || tv == T_ERRO) return T_ERRO;
    const char *nome = filho(alvo, 0)->lexema;
    if (ta == T_VETOR) {
        ERRO_TOK(igual, "nao e possivel atribuir ao vetor '%s' inteiro; use um indice", nome);
        return T_ERRO;
    }
    if (tv != T_INT) {
        ERRO_TOK(igual, "atribuicao incompativel: '%s' e int, mas a expressao e %s",
                 nome, tipo_nome(tv));
        return T_ERRO;
    }
    return T_INT;
}

/* simple-expression -> add relop add | add
   additive-expression -> additive addop term | term
   term -> term mulop factor | factor */
static Tipo expr_binaria(No *n) {
    if (nfilhos(n) == 1) {
        Tipo t = tipo_expr(filho(n, 0));
        herdar_constante(n, filho(n, 0));
        return t;
    }
    const No *operador = filho(filho(n, 1), 0);
    No *esq = filho(n, 0), *dir = filho(n, 2);
    Tipo l = tipo_expr(esq);
    Tipo r = tipo_expr(dir);
    if (l == T_ERRO || r == T_ERRO) return T_ERRO;
    int ruim = 0;
    if (l != T_INT) {
        ERRO_TOK(operador, "operador '%s' exige operandos int, mas o operando esquerdo e %s",
                 operador->lexema, tipo_nome(l));
        ruim = 1;
    }
    if (r != T_INT) {
        ERRO_TOK(operador, "operador '%s' exige operandos int, mas o operando direito e %s",
                 operador->lexema, tipo_nome(r));
        ruim = 1;
    }
    if (ruim) return T_ERRO;

    const char *op = operador->lexema;
    if (strcmp(op, "/") == 0 && dir->eh_constante && dir->valor == 0) {
        ERRO_TOK(operador, "divisao por zero (o divisor e a constante 0)");
        return T_ERRO;
    }
    /* dobra de constantes */
    if (esq->eh_constante && dir->eh_constante) {
        long long a = esq->valor, b = dir->valor, v = 0;
        if      (!strcmp(op, "+"))  v = a + b;
        else if (!strcmp(op, "-"))  v = a - b;
        else if (!strcmp(op, "*"))  v = a * b;
        else if (!strcmp(op, "/"))  v = a / b;
        else if (!strcmp(op, "<"))  v = a < b;
        else if (!strcmp(op, "<=")) v = a <= b;
        else if (!strcmp(op, ">"))  v = a > b;
        else if (!strcmp(op, ">=")) v = a >= b;
        else if (!strcmp(op, "==")) v = a == b;
        else if (!strcmp(op, "!=")) v = a != b;
        n->eh_constante = 1;
        n->valor = truncar32(v);
    }
    return T_INT;
}

/* factor -> ( expression ) | var | call | NUM */
static Tipo expr_factor(No *f) {
    No *c = filho(f, 0);
    if (eh_token(c, "ABRE_PARENTESE")) {
        Tipo t = tipo_expr(filho(f, 1));
        herdar_constante(f, filho(f, 1));
        return t;
    }
    if (eh_token(c, "NUM")) {
        long long v = strtoll(c->lexema, NULL, 10);
        if (v > INT_MAX) {
            ERRO_TOK(c, "numero '%s' nao cabe em um int de 32 bits (maximo %d)",
                     c->lexema, INT_MAX);
            return T_ERRO;
        }
        f->eh_constante = 1;
        f->valor = (int)v;
        return T_INT;
    }
    return tipo_expr(c);
}

/* call -> ID ( args )     args -> arg-list | eps */
static Tipo expr_chamada(No *call) {
    No *id = filho(call, 0);
    No *args = filho(call, 2);
    Lista as = {0};
    if (eh(filho(args, 0), "arg-list")) coletar_virgulas(filho(args, 0), &as);
    for (int i = 0; i < as.n; i++) tipo_expr(as.v[i]);

    Tipo resultado = T_ERRO;
    Simbolo *s = tab_buscar(id->lexema);
    if (!s) {
        ERRO_TOK(id, "funcao '%s' nao foi declarada", id->lexema);
    } else if (s->cat != CAT_FUNCAO) {
        ERRO_TOK(id, "'%s' nao e uma funcao", id->lexema);
    } else {
        call->simbolo = s;
        resultado = s->tipo;
        if (as.n != s->nparams) {
            ERRO_TOK(id, "funcao '%s' espera %d argumento(s), mas recebeu %d",
                     id->lexema, s->nparams, as.n);
        } else {
            for (int i = 0; i < as.n; i++) {
                Tipo ta = as.v[i]->tipo;
                if (ta != T_ERRO && s->tparams[i] != T_ERRO && ta != s->tparams[i])
                    ERRO(as.v[i], "argumento %d da chamada a '%s': esperado %s, encontrado %s",
                         i + 1, id->lexema, tipo_nome(s->tparams[i]), tipo_nome(ta));
            }
        }
    }
    lista_liberar(&as);
    return resultado;
}

/* Calcula o tipo de uma expressao e guarda em n->tipo. */
static Tipo tipo_expr(No *n) {
    Tipo t = T_ERRO;
    if (eh(n, "expression"))              t = expr_expression(n);
    else if (eh(n, "simple-expression") ||
             eh(n, "additive-expression") ||
             eh(n, "term"))               t = expr_binaria(n);
    else if (eh(n, "factor"))             t = expr_factor(n);
    else if (eh(n, "var"))                t = expr_var(n);
    else if (eh(n, "call"))               t = expr_chamada(n);
    n->tipo = t;
    return t;
}

/* programa */

static void predefinir_funcoes(void) {
    /* int input(void) e void output(int) */
    Simbolo *in = tab_inserir("input", CAT_FUNCAO, T_INT, 0, 0);
    in->tparams = calloc(1, sizeof(Tipo));
    Simbolo *out = tab_inserir("output", CAT_FUNCAO, T_VOID, 0, 0);
    out->nparams = 1;
    out->tparams = calloc(1, sizeof(Tipo));
    out->tparams[0] = T_INT;
}

/* declaration-list -> declaration-list declaration | declaration */
static void coletar_declaracoes(No *lista, Lista *saida) {
    if (nfilhos(lista) == 2) {
        coletar_declaracoes(filho(lista, 0), saida);
        lista_add(saida, filho(lista, 1));
    } else {
        lista_add(saida, filho(lista, 0));
    }
}

int analisar_semantica(No *raiz, int imprimir_escopos) {
    int antes = erros_do_tipo(ERR_SEMANTICO);
    tab_iniciar(imprimir_escopos);
    predefinir_funcoes();

    Lista decls = {0};
    coletar_declaracoes(filho(raiz, 0), &decls);
    for (int i = 0; i < decls.n; i++) {
        No *d = filho(decls.v[i], 0);
        if (eh(d, "fun-declaration")) visitar_funcao(d);
        else                          declarar_var(d);
    }
    lista_liberar(&decls);

    Simbolo *m = tab_buscar("main");
    if (!m)
        erro_registrar(ERR_SEMANTICO, 0, 0, "a funcao 'main' nao foi definida");
    else if (m->cat != CAT_FUNCAO)
        erro_registrar(ERR_SEMANTICO, m->linha, m->coluna, "'main' deve ser uma funcao");
    else if (m->nparams != 0)
        erro_registrar(ERR_SEMANTICO, m->linha, m->coluna,
                       "a funcao 'main' nao deve receber parametros");

    tab_sair();
    return erros_do_tipo(ERR_SEMANTICO) - antes;
}
