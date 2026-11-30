/* Gerador de codigo MIPS para C-, sobre a arvore do Bison anotada pelo semantico.

   Estrategia (simples e correta, sem otimizacao):
   - toda expressao deixa o resultado em $t0; temporarios vao para a pilha;
   - chamada: argumentos empilhados na ordem (o 1o fica no endereco mais alto),
     'jal', e quem chama desempilha os argumentos; retorno em $v0;
   - quadro da funcao:   fp+8+4*k  parametros      fp+4  $ra salvo
                         fp+0      $fp antigo      fp-4... variaveis locais
   - globais na secao .data; vetores locais ficam no quadro; um parametro vetor
     guarda o ENDERECO do vetor;
   - input -> syscall 5; output -> syscall 1 (+ quebra de linha). */
#include "gerador.h"

#include "simbolos.h"

#include <limits.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static FILE *out;
static int contador_rotulos;
static const char *funcao_atual;

/* ---------- utilitarios sobre a arvore (iguais aos do semantico) ---------- */

static int eh(const No *n, const char *regra) { return n && !n->tipo_token && strcmp(n->rotulo, regra) == 0; }
static int eh_token(const No *n, const char *tipo) { return n && n->tipo_token && strcmp(n->tipo_token, tipo) == 0; }
static int nfilhos(const No *n) { int c = 0; for (const No *f = n->filho; f; f = f->irmao) c++; return c; }
static No *filho(const No *n, int i) { for (No *f = n->filho; f; f = f->irmao) if (i-- == 0) return f; return NULL; }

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
static void coletar_sequencia(No *lista, Lista *saida) {
    if (nfilhos(lista) == 2) { coletar_sequencia(filho(lista, 0), saida); lista_add(saida, filho(lista, 1)); }
}
static void coletar_virgulas(No *lista, Lista *saida) {
    if (nfilhos(lista) == 3) { coletar_virgulas(filho(lista, 0), saida); lista_add(saida, filho(lista, 2)); }
    else lista_add(saida, filho(lista, 0));
}
static void coletar_declaracoes(No *lista, Lista *saida) {
    if (nfilhos(lista) == 2) { coletar_declaracoes(filho(lista, 0), saida); lista_add(saida, filho(lista, 1)); }
    else lista_add(saida, filho(lista, 0));
}

/* ------------------------------- emissao ---------------------------------- */

static void emit(const char *fmt, ...) {            /* instrucao (indentada) */
    va_list ap;
    fputs("    ", out);
    va_start(ap, fmt); vfprintf(out, fmt, ap); va_end(ap);
    fputc('\n', out);
}
static void emit_rotulo(const char *fmt, ...) {     /* rotulo "xxx:" */
    va_list ap;
    va_start(ap, fmt); vfprintf(out, fmt, ap); va_end(ap);
    fputs(":\n", out);
}
static int novo_rotulo(void) { return ++contador_rotulos; }
static void push_t0(void) { emit("addiu $sp, $sp, -4"); emit("sw $t0, 0($sp)"); }
static void pop(const char *reg) { emit("lw %s, 0($sp)", reg); emit("addiu $sp, $sp, 4"); }

/* --------------------------- acesso a variaveis --------------------------- */

static int eh_vetor(const Simbolo *s) { return s->cat == CAT_VETOR || s->cat == CAT_PARAM_VETOR; }

/* endereco-base de um vetor no registrador reg */
static void endereco_base(const Simbolo *s, const char *reg) {
    if (s->cat == CAT_PARAM_VETOR)  emit("lw %s, %d($fp)", reg, s->offset);   /* parametro guarda o endereco */
    else if (s->nivel == 0)         emit("la %s, g_%s", reg, s->nome);
    else                            emit("addiu %s, $fp, %d", reg, s->offset);
}
static void carregar_escalar(const Simbolo *s) {        /* valor -> $t0 */
    if (s->nivel == 0) { emit("la $t2, g_%s", s->nome); emit("lw $t0, 0($t2)"); }
    else               emit("lw $t0, %d($fp)", s->offset);
}
static void armazenar_escalar(const Simbolo *s) {       /* $t0 -> variavel */
    if (s->nivel == 0) { emit("la $t2, g_%s", s->nome); emit("sw $t0, 0($t2)"); }
    else               emit("sw $t0, %d($fp)", s->offset);
}

/* ------------------------------- expressoes ------------------------------- */

static void gerar_expr(No *e);

static void gerar_var(No *v) {
    Simbolo *s = v->simbolo;
    if (nfilhos(v) == 4) {                              /* v[i] */
        gerar_expr(filho(v, 2));
        emit("sll $t0, $t0, 2");
        endereco_base(s, "$t1");
        emit("addu $t2, $t1, $t0");
        emit("lw $t0, 0($t2)");
    } else if (eh_vetor(s)) {
        endereco_base(s, "$t0");                        /* vetor inteiro: passa o endereco */
    } else {
        carregar_escalar(s);
    }
}

static void gerar_atribuicao(No *e) {
    No *alvo = filho(e, 0);
    Simbolo *s = alvo->simbolo;
    if (nfilhos(alvo) == 4) {                           /* v[i] = expr */
        gerar_expr(filho(e, 2));
        push_t0();
        gerar_expr(filho(alvo, 2));
        emit("sll $t0, $t0, 2");
        endereco_base(s, "$t1");
        emit("addu $t2, $t1, $t0");
        pop("$t3");
        emit("sw $t3, 0($t2)");
        emit("move $t0, $t3");
    } else {                                            /* x = expr */
        gerar_expr(filho(e, 2));
        armazenar_escalar(s);
    }
}

static void gerar_binaria(No *n) {
    const char *op = filho(filho(n, 1), 0)->lexema;
    gerar_expr(filho(n, 0));
    push_t0();
    gerar_expr(filho(n, 2));
    pop("$t1");                                         /* $t1 = esquerda, $t0 = direita */
    if      (!strcmp(op, "+"))  emit("addu $t0, $t1, $t0");
    else if (!strcmp(op, "-"))  emit("subu $t0, $t1, $t0");
    else if (!strcmp(op, "*"))  emit("mul $t0, $t1, $t0");
    else if (!strcmp(op, "/"))  { emit("div $t1, $t0"); emit("mflo $t0"); }
    else if (!strcmp(op, "<"))  emit("slt $t0, $t1, $t0");
    else if (!strcmp(op, ">"))  emit("slt $t0, $t0, $t1");
    else if (!strcmp(op, "<=")) { emit("slt $t0, $t0, $t1"); emit("xori $t0, $t0, 1"); }
    else if (!strcmp(op, ">=")) { emit("slt $t0, $t1, $t0"); emit("xori $t0, $t0, 1"); }
    else if (!strcmp(op, "==")) { emit("xor $t0, $t1, $t0"); emit("sltiu $t0, $t0, 1"); }
    else if (!strcmp(op, "!=")) { emit("xor $t0, $t1, $t0"); emit("sltu $t0, $zero, $t0"); }
}

static void gerar_chamada(No *c) {
    No *id = filho(c, 0);
    Lista as = {0};
    No *args = filho(c, 2);
    if (eh(filho(args, 0), "arg-list")) coletar_virgulas(filho(args, 0), &as);
    const Simbolo *s = c->simbolo;

    if (s && s->linha == 0 && !strcmp(id->lexema, "input")) {          /* int input(void) */
        emit("li $v0, 5");
        emit("syscall");
        emit("move $t0, $v0");
    } else if (s && s->linha == 0 && !strcmp(id->lexema, "output")) {  /* void output(int) */
        gerar_expr(as.v[0]);
        emit("move $a0, $t0");
        emit("li $v0, 1");
        emit("syscall");
        emit("li $a0, 10");                                            /* quebra de linha */
        emit("li $v0, 11");
        emit("syscall");
    } else {
        for (int i = 0; i < as.n; i++) { gerar_expr(as.v[i]); push_t0(); }
        emit("jal f_%s", id->lexema);
        if (as.n) emit("addiu $sp, $sp, %d", 4 * as.n);
        emit("move $t0, $v0");
    }
    lista_liberar(&as);
}

static void gerar_expr(No *n) {
    if (eh(n, "expression")) {
        if (nfilhos(n) == 1) gerar_expr(filho(n, 0));
        else                 gerar_atribuicao(n);
    } else if (eh(n, "simple-expression") || eh(n, "additive-expression") || eh(n, "term")) {
        if (nfilhos(n) == 1) gerar_expr(filho(n, 0));
        else                 gerar_binaria(n);
    } else if (eh(n, "factor")) {
        No *c = filho(n, 0);
        if (eh_token(c, "ABRE_PARENTESE")) gerar_expr(filho(n, 1));
        else if (eh_token(c, "NUM"))       emit("li $t0, %ld", strtol(c->lexema, NULL, 10));
        else                               gerar_expr(c);
    } else if (eh(n, "var")) {
        gerar_var(n);
    } else if (eh(n, "call")) {
        gerar_chamada(n);
    }
}

/* -------------------------------- comandos -------------------------------- */

static void gerar_stmt(No *s);

static void gerar_composto(No *c) {
    Lista cmds = {0};
    coletar_sequencia(filho(c, 2), &cmds);              /* declaracoes locais nao geram codigo */
    for (int i = 0; i < cmds.n; i++) gerar_stmt(cmds.v[i]);
    lista_liberar(&cmds);
}

static void gerar_stmt(No *s) {
    No *c = filho(s, 0);
    if (eh(c, "compound-stmt")) {
        gerar_composto(c);
    } else if (eh(c, "expression-stmt")) {
        if (nfilhos(c) == 2) gerar_expr(filho(c, 0));
    } else if (eh(c, "selection-stmt")) {
        int l_senao = novo_rotulo(), l_fim = novo_rotulo();
        int tem_else = nfilhos(c) == 7;
        emit("# if");
        gerar_expr(filho(c, 2));
        emit("beq $t0, $zero, L%d", l_senao);
        gerar_stmt(filho(c, 4));
        if (tem_else) {
            emit("j L%d", l_fim);
            emit_rotulo("L%d", l_senao);
            gerar_stmt(filho(c, 6));
            emit_rotulo("L%d", l_fim);
        } else {
            emit_rotulo("L%d", l_senao);
        }
    } else if (eh(c, "iteration-stmt")) {
        int l_ini = novo_rotulo(), l_fim = novo_rotulo();
        emit("# while");
        emit_rotulo("L%d", l_ini);
        gerar_expr(filho(c, 2));
        emit("beq $t0, $zero, L%d", l_fim);
        gerar_stmt(filho(c, 4));
        emit("j L%d", l_ini);
        emit_rotulo("L%d", l_fim);
    } else if (eh(c, "return-stmt")) {
        if (nfilhos(c) == 3) {
            gerar_expr(filho(c, 1));
            emit("move $v0, $t0");
        }
        emit("j f_%s_fim", funcao_atual);
    }
}

/* ------------------------- funcoes e programa ----------------------------- */

static int cursor;                                      /* proximo deslocamento negativo */

static void offsets_stmt(No *s);

static void offsets_composto(No *c) {
    Lista locais = {0}, cmds = {0};
    coletar_sequencia(filho(c, 1), &locais);
    coletar_sequencia(filho(c, 2), &cmds);
    for (int i = 0; i < locais.n; i++) {
        No *v = locais.v[i];
        long tam = nfilhos(v) == 6 ? strtol(filho(v, 3)->lexema, NULL, 10) : 1;
        cursor -= 4 * (int)tam;
        if (v->simbolo) v->simbolo->offset = cursor;
    }
    for (int i = 0; i < cmds.n; i++) offsets_stmt(cmds.v[i]);
    lista_liberar(&locais);
    lista_liberar(&cmds);
}

static void offsets_stmt(No *s) {
    No *c = filho(s, 0);
    if (eh(c, "compound-stmt")) offsets_composto(c);
    else if (eh(c, "selection-stmt")) {
        offsets_stmt(filho(c, 4));
        if (nfilhos(c) == 7) offsets_stmt(filho(c, 6));
    } else if (eh(c, "iteration-stmt")) offsets_stmt(filho(c, 4));
}

static void gerar_funcao(No *f) {
    No *id = filho(f, 1);
    No *params = filho(f, 3);
    Lista ps = {0};
    if (eh(filho(params, 0), "param-list")) coletar_virgulas(filho(params, 0), &ps);

    /* deslocamentos: parametros acima do $fp, locais abaixo */
    for (int i = 0; i < ps.n; i++)
        if (ps.v[i]->simbolo) ps.v[i]->simbolo->offset = 8 + 4 * (ps.n - 1 - i);
    cursor = 0;
    offsets_composto(filho(f, 5));
    int quadro = -cursor;

    funcao_atual = id->lexema;
    fprintf(out, "\n# funcao %s (%d parametro(s), %d byte(s) de locais)\n", id->lexema, ps.n, quadro);
    emit_rotulo("f_%s", id->lexema);
    emit("addiu $sp, $sp, -8");
    emit("sw $ra, 4($sp)");
    emit("sw $fp, 0($sp)");
    emit("move $fp, $sp");
    if (quadro) emit("addiu $sp, $sp, -%d", quadro);
    gerar_composto(filho(f, 5));
    emit_rotulo("f_%s_fim", id->lexema);
    emit("move $sp, $fp");
    emit("lw $fp, 0($sp)");
    emit("lw $ra, 4($sp)");
    emit("addiu $sp, $sp, 8");
    emit("jr $ra");
    lista_liberar(&ps);
}

int gerar_mips(No *raiz, FILE *saida) {
    out = saida;
    contador_rotulos = 0;
    Lista decls = {0};
    coletar_declaracoes(filho(raiz, 0), &decls);

    fputs("# Codigo MIPS gerado pelo compilador C-\n", out);
    fputs("# Carregue este arquivo no MARS ou no SPIM e execute.\n\n", out);
    fputs("    .data\n", out);
    for (int i = 0; i < decls.n; i++) {
        No *d = filho(decls.v[i], 0);
        if (!eh(d, "var-declaration")) continue;
        const char *nome = filho(d, 1)->lexema;
        if (nfilhos(d) == 6)
            fprintf(out, "g_%s: .space %ld\n", nome, 4 * strtol(filho(d, 3)->lexema, NULL, 10));
        else
            fprintf(out, "g_%s: .word 0\n", nome);
    }
    fputs("\n    .text\n    .globl main\n", out);
    fputs("main:                       # ponto de entrada: chama main() de C-\n", out);
    emit("jal f_main");
    emit("li $v0, 10");
    emit("syscall");
    for (int i = 0; i < decls.n; i++) {
        No *d = filho(decls.v[i], 0);
        if (eh(d, "fun-declaration")) gerar_funcao(d);
    }
    lista_liberar(&decls);
    return ferror(out) ? 1 : 0;
}
