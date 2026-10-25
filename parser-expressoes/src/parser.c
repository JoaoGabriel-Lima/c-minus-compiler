#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Terminais: TOK_NUM ... TOK_END (lexer.h).
   Nao terminais: NT_E ... NT_P. A tabela LL(1) esta implementada diretamente abaixo. */
enum { NT_E = TOK_COUNT, NT_E1, NT_T, NT_T1, NT_F, NT_F1, NT_P };
enum { NONTERMINAL_COUNT = 7, MAX_RHS = 3 };

static const char *nonterminal_names[] = {"E", "E'", "T", "T'", "F", "F'", "P"};

/* Colunas: num ( ) + - * / ^ $ . Zero representa erro. */
static const int table[NONTERMINAL_COUNT][TOK_COUNT] = {
/* E  */ { 1,  1,  0, 0, 0, 0, 0,  0, 0},
/* E' */ { 0,  0,  4, 2, 3, 0, 0,  0, 4},
/* T  */ { 5,  5,  0, 0, 0, 0, 0,  0, 0},
/* T' */ { 0,  0,  8, 8, 8, 6, 7,  0, 8},
/* F  */ { 9,  9,  0, 0, 0, 0, 0,  0, 0},
/* F' */ { 0,  0, 11,11,11,11,11, 10,11},
/* P  */ {13, 12,  0, 0, 0, 0, 0,  0, 0}
};

typedef struct {
    int lhs;
    int len;
    int rhs[MAX_RHS];
} Production;

static const Production rules[] = {
    {0, 0, {0}},
    {NT_E,  2, {NT_T, NT_E1}},                   /* (1) E  -> T E' */
    {NT_E1, 3, {TOK_PLUS, NT_T, NT_E1}},         /* (2) E' -> + T E' */
    {NT_E1, 3, {TOK_MINUS, NT_T, NT_E1}},        /* (3) E' -> - T E' */
    {NT_E1, 0, {0}},                            /* (4) E' -> eps */
    {NT_T,  2, {NT_F, NT_T1}},                   /* (5) T  -> F T' */
    {NT_T1, 3, {TOK_STAR, NT_F, NT_T1}},         /* (6) T' -> * F T' */
    {NT_T1, 3, {TOK_SLASH, NT_F, NT_T1}},        /* (7) T' -> / F T' */
    {NT_T1, 0, {0}},                            /* (8) T' -> eps */
    {NT_F,  2, {NT_P, NT_F1}},                   /* (9) F  -> P F' */
    {NT_F1, 2, {TOK_POWER, NT_F}},               /* (10) F' -> ^ F */
    {NT_F1, 0, {0}},                            /* (11) F' -> eps */
    {NT_P,  3, {TOK_LPAREN, NT_E, TOK_RPAREN}},  /* (12) P  -> ( E ) */
    {NT_P,  1, {TOK_NUM}}                        /* (13) P  -> num */
};

typedef struct Node {
    int symbol;
    char *lexeme;
    struct Node *children[MAX_RHS];
    int count;
} Node;

typedef struct {
    int symbol;
    Node *node;
} Entry;

typedef struct {
    Entry *items;
    size_t count;
    size_t capacity;
} Stack;

typedef struct TreePrefix {
    const struct TreePrefix *parent;
    int last;
} TreePrefix;

static const char *name_of(int symbol) {
    if (symbol == -1) return "eps";
    if (symbol < TOK_COUNT) return token_name((TokenType)symbol);
    return nonterminal_names[symbol - NT_E];
}

static Node *new_node(int symbol) {
    Node *node = calloc(1, sizeof(*node));
    if (node) node->symbol = symbol;
    return node;
}

static char *duplicate_string(const char *text) {
    size_t length = strlen(text) + 1;
    char *copy = malloc(length);
    if (copy) memcpy(copy, text, length);
    return copy;
}

static void free_tree(Node *node) {
    if (!node) return;
    for (int i = 0; i < node->count; ++i) free_tree(node->children[i]);
    free(node->lexeme);
    free(node);
}

static int push(Stack *stack, int symbol, Node *node) {
    if (stack->count == stack->capacity) {
        size_t capacity = stack->capacity ? stack->capacity * 2 : 32;
        Entry *memory = realloc(stack->items, capacity * sizeof(*memory));
        if (!memory) return 0;
        stack->items = memory;
        stack->capacity = capacity;
    }
    stack->items[stack->count++] = (Entry){symbol, node};
    return 1;
}

static void print_stack(const Stack *stack) {
    for (size_t i = 0; i < stack->count; ++i)
        printf("%s%s", i ? " " : "", name_of(stack->items[i].symbol));
}

static void print_input(const TokenList *tokens, size_t index) {
    for (size_t i = index; i < tokens->count; ++i)
        printf("%s%s", i == index ? "" : " ", token_name(tokens->items[i].type));
}

static void print_step(size_t step, const Stack *stack, const TokenList *tokens,
                       size_t index, const char *action) {
    printf("%3zu | ", step);
    print_stack(stack);
    printf(" | ");
    print_input(tokens, index);
    printf(" | %s\n", action);
}

static void print_tree_prefix(const TreePrefix *prefix) {
    if (!prefix) return;
    print_tree_prefix(prefix->parent);
    fputs(prefix->last ? "    " : "|   ", stdout);
}

static void print_tree(const Node *node, const TreePrefix *prefix, int last) {
    if (!node) return;
    print_tree_prefix(prefix);
    printf("%s%s", last ? "`-- " : "|-- ", name_of(node->symbol));
    if (node->lexeme) printf(" [%s]", node->lexeme);
    putchar('\n');
    TreePrefix next = {prefix, last};
    for (int i = 0; i < node->count; ++i)
        print_tree(node->children[i], &next, i == node->count - 1);
}

static void report_expected(int nonterminal, const Token *got) {
    printf("Erro sintatico na linha %zu, coluna %zu: recebido '%s' (%s).\n",
           got->line, got->column, got->lexeme, token_name(got->type));
    printf("Esperado em %s: ", name_of(nonterminal));
    int comma = 0;
    for (int t = 0; t < TOK_COUNT; ++t) {
        if (table[nonterminal - NT_E][t] != 0) {
            printf("%s%s", comma ? ", " : "", token_name((TokenType)t));
            comma = 1;
        }
    }
    putchar('\n');
}

int parse(const TokenList *tokens, int show_steps) {
    Stack stack = {0};
    Node *root = new_node(NT_E);
    int ok = 0;
    size_t index = 0, step = 1;
    if (!root || !push(&stack, TOK_END, NULL) || !push(&stack, NT_E, root)) {
        fputs("Erro de memoria na inicializacao do parser.\n", stderr);
        goto cleanup;
    }

    if (show_steps) {
        puts("=== ANALISE SINTATICA LL(1) (item 1c) ===");
        puts("Pilha apresentada da base ao topo; entrada em tipos de token.");
        puts("N | Pilha | Entrada | Acao");
    }

    while (stack.count) {
        Entry topo = stack.items[stack.count - 1];
        const Token *proximo_token = &tokens->items[index];
        char action[128];

        if (topo.symbol < TOK_COUNT) {
            if (topo.symbol != (int)proximo_token->type) {
                if (show_steps) print_step(step, &stack, tokens, index, "erro: terminal diferente");
                printf("Erro sintatico na linha %zu, coluna %zu: recebido '%s'; esperado '%s'.\n",
                       proximo_token->line, proximo_token->column, proximo_token->lexeme,
                       name_of(topo.symbol));
                break;
            }
            if (topo.symbol == TOK_END) {
                if (show_steps) print_step(step, &stack, tokens, index, "aceita");
                ok = 1;
                break;
            }
            if (topo.node) {
                topo.node->lexeme = duplicate_string(proximo_token->lexeme);
                if (!topo.node->lexeme) {
                    fputs("Erro de memoria.\n", stderr);
                    goto cleanup;
                }
            }
            snprintf(action, sizeof(action), "match %s", name_of(topo.symbol));
            if (show_steps) print_step(step, &stack, tokens, index, action);
            --stack.count;
            ++index;
        } else {
            int numero_regra = table[topo.symbol - NT_E][proximo_token->type];
            if (numero_regra == 0) {
                if (show_steps) print_step(step, &stack, tokens, index, "erro: celula vazia");
                report_expected(topo.symbol, proximo_token);
                break;
            }
            snprintf(action, sizeof(action), "regra %d", numero_regra);
            if (show_steps) print_step(step, &stack, tokens, index, action);
            --stack.count;
            const Production *prod = &rules[numero_regra];
            if (prod->lhs != topo.symbol) {
                fputs("Erro interno: tabela e producoes inconsistentes.\n", stderr);
                goto cleanup;
            }
            if (prod->len == 0) {
                Node *epsilon = new_node(-1);
                if (!epsilon) {
                    fputs("Erro de memoria.\n", stderr);
                    goto cleanup;
                }
                topo.node->children[0] = epsilon;
                topo.node->count = 1;
            } else {
                for (int j = 0; j < prod->len; ++j) {
                    Node *child = new_node(prod->rhs[j]);
                    if (!child) {
                        fputs("Erro de memoria.\n", stderr);
                        goto cleanup;
                    }
                    topo.node->children[topo.node->count++] = child;
                }
                /* Empilhamos ao contrário para ler a produção da esquerda para a direita. */
                for (int j = prod->len - 1; j >= 0; --j)
                    if (!push(&stack, prod->rhs[j], topo.node->children[j])) {
                        fputs("Erro de memoria na pilha.\n", stderr);
                        goto cleanup;
                    }
            }
        }
        ++step;
    }

    if (ok) {
        puts("\nResultado: EXPRESSAO VALIDA.");
        puts("\n=== ARVORE SINTATICA COMPLETA ===");
        /* Exibimos a raiz separadamente para evitar recuo artificial. */
        puts("E");
        for (int i = 0; i < root->count; ++i)
            print_tree(root->children[i], NULL, i == root->count - 1);
    } else {
        puts("Resultado: EXPRESSAO INVALIDA.");
    }
cleanup:
    free(stack.items);
    free_tree(root);
    return ok;
}
