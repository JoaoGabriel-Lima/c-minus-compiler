/* Analisador sintatico C-Minus gerado com GNU Bison.
   Gramatica conforme BNF/C-Syntax.pdf, integrada ao scanner Flex da entrega 1. */
%code requires {
#include "arvore.h"
}
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore.h"
#include "erros.h"

extern int yylex(void);
extern int erro_lexico;
extern No *raiz_sintatica;
void yyerror(const char *mensagem);
%}

%define parse.error detailed
%define parse.lac full
%locations
%union { No *no; }

%token <no> ID "identificador" NUM "numero"
%token <no> IF "if" ELSE "else" INT "int" RETURN "return" VOID "void" WHILE "while"
%token <no> MENOR_IGUAL "<=" MAIOR_IGUAL ">=" IGUAL "==" DIFERENTE "!="
%token <no> MAIS "+" MENOS "-" MULTIPLICACAO "*" DIVISAO "/"
%token <no> MENOR "<" MAIOR ">" ATRIBUICAO "="
%token <no> PONTO_VIRGULA ";" VIRGULA ","
%token <no> ABRE_PARENTESE "(" FECHA_PARENTESE ")"
%token <no> ABRE_COLCHETE "[" FECHA_COLCHETE "]"
%token <no> ABRE_CHAVE "{" FECHA_CHAVE "}"
%token INVALIDO "token invalido"

/* Resolve o else associado ao if mais proximo. */
%nonassoc SEM_ELSE
%nonassoc ELSE

%type <no> declaration_list declaration var_declaration type_specifier
%type <no> fun_declaration params param_list param compound_stmt local_declarations
%type <no> statement_list statement expression_stmt selection_stmt iteration_stmt
%type <no> return_stmt expression var simple_expression relop additive_expression
%type <no> addop term mulop factor call args arg_list
%destructor { liberar_arvore($$); } <no>
%start program

%%

program
    : declaration_list
        { raiz_sintatica = criar_no("program", 1, $1); }
    ;

declaration_list
    : declaration_list declaration { $$ = criar_no("declaration-list", 2, $1, $2); }
    | declaration                  { $$ = criar_no("declaration-list", 1, $1); }
    ;

declaration
    : var_declaration { $$ = criar_no("declaration", 1, $1); }
    | fun_declaration { $$ = criar_no("declaration", 1, $1); }
    ;

var_declaration
    : type_specifier ID PONTO_VIRGULA
        { $$ = criar_no("var-declaration", 3, $1, $2, $3); }
    | type_specifier ID ABRE_COLCHETE NUM FECHA_COLCHETE PONTO_VIRGULA
        { $$ = criar_no("var-declaration", 6, $1, $2, $3, $4, $5, $6); }
    ;

type_specifier
    : INT  { $$ = criar_no("type-specifier", 1, $1); }
    | VOID { $$ = criar_no("type-specifier", 1, $1); }
    ;

fun_declaration
    : type_specifier ID ABRE_PARENTESE params FECHA_PARENTESE compound_stmt
        { $$ = criar_no("fun-declaration", 6, $1, $2, $3, $4, $5, $6); }
    ;

params
    : param_list { $$ = criar_no("params", 1, $1); }
    | VOID       { $$ = criar_no("params", 1, $1); }
    ;

param_list
    : param_list VIRGULA param { $$ = criar_no("param-list", 3, $1, $2, $3); }
    | param                   { $$ = criar_no("param-list", 1, $1); }
    ;

param
    : type_specifier ID
        { $$ = criar_no("param", 2, $1, $2); }
    | type_specifier ID ABRE_COLCHETE FECHA_COLCHETE
        { $$ = criar_no("param", 4, $1, $2, $3, $4); }
    ;

compound_stmt
    : ABRE_CHAVE local_declarations statement_list FECHA_CHAVE
        { $$ = criar_no("compound-stmt", 4, $1, $2, $3, $4); }
    ;

local_declarations
    : local_declarations var_declaration
        { $$ = criar_no("local-declarations", 2, $1, $2); }
    | /* vazio */ { $$ = criar_no("local-declarations", 1, criar_no("eps", 0)); }
    ;

statement_list
    : statement_list statement
        { $$ = criar_no("statement-list", 2, $1, $2); }
    | /* vazio */ { $$ = criar_no("statement-list", 1, criar_no("eps", 0)); }
    ;

statement
    : expression_stmt { $$ = criar_no("statement", 1, $1); }
    | compound_stmt   { $$ = criar_no("statement", 1, $1); }
    | selection_stmt  { $$ = criar_no("statement", 1, $1); }
    | iteration_stmt  { $$ = criar_no("statement", 1, $1); }
    | return_stmt     { $$ = criar_no("statement", 1, $1); }
    ;

expression_stmt
    : expression PONTO_VIRGULA { $$ = criar_no("expression-stmt", 2, $1, $2); }
    | PONTO_VIRGULA            { $$ = criar_no("expression-stmt", 1, $1); }
    ;

selection_stmt
    : IF ABRE_PARENTESE expression FECHA_PARENTESE statement %prec SEM_ELSE
        { $$ = criar_no("selection-stmt", 5, $1, $2, $3, $4, $5); }
    | IF ABRE_PARENTESE expression FECHA_PARENTESE statement ELSE statement
        { $$ = criar_no("selection-stmt", 7, $1, $2, $3, $4, $5, $6, $7); }
    ;

iteration_stmt
    : WHILE ABRE_PARENTESE expression FECHA_PARENTESE statement
        { $$ = criar_no("iteration-stmt", 5, $1, $2, $3, $4, $5); }
    ;

return_stmt
    : RETURN PONTO_VIRGULA            { $$ = criar_no("return-stmt", 2, $1, $2); }
    | RETURN expression PONTO_VIRGULA { $$ = criar_no("return-stmt", 3, $1, $2, $3); }
    ;

expression
    : var ATRIBUICAO expression { $$ = criar_no("expression", 3, $1, $2, $3); }
    | simple_expression         { $$ = criar_no("expression", 1, $1); }
    ;

var
    : ID                                      { $$ = criar_no("var", 1, $1); }
    | ID ABRE_COLCHETE expression FECHA_COLCHETE
        { $$ = criar_no("var", 4, $1, $2, $3, $4); }
    ;

simple_expression
    : additive_expression relop additive_expression
        { $$ = criar_no("simple-expression", 3, $1, $2, $3); }
    | additive_expression
        { $$ = criar_no("simple-expression", 1, $1); }
    ;

relop
    : MENOR_IGUAL { $$ = criar_no("relop", 1, $1); }
    | MENOR       { $$ = criar_no("relop", 1, $1); }
    | MAIOR       { $$ = criar_no("relop", 1, $1); }
    | MAIOR_IGUAL { $$ = criar_no("relop", 1, $1); }
    | IGUAL       { $$ = criar_no("relop", 1, $1); }
    | DIFERENTE   { $$ = criar_no("relop", 1, $1); }
    ;

additive_expression
    : additive_expression addop term
        { $$ = criar_no("additive-expression", 3, $1, $2, $3); }
    | term { $$ = criar_no("additive-expression", 1, $1); }
    ;

addop
    : MAIS  { $$ = criar_no("addop", 1, $1); }
    | MENOS { $$ = criar_no("addop", 1, $1); }
    ;

term
    : term mulop factor { $$ = criar_no("term", 3, $1, $2, $3); }
    | factor            { $$ = criar_no("term", 1, $1); }
    ;

mulop
    : MULTIPLICACAO { $$ = criar_no("mulop", 1, $1); }
    | DIVISAO        { $$ = criar_no("mulop", 1, $1); }
    ;

factor
    : ABRE_PARENTESE expression FECHA_PARENTESE
        { $$ = criar_no("factor", 3, $1, $2, $3); }
    | var  { $$ = criar_no("factor", 1, $1); }
    | call { $$ = criar_no("factor", 1, $1); }
    | NUM  { $$ = criar_no("factor", 1, $1); }
    ;

call
    : ID ABRE_PARENTESE args FECHA_PARENTESE
        { $$ = criar_no("call", 4, $1, $2, $3, $4); }
    ;

args
    : arg_list { $$ = criar_no("args", 1, $1); }
    | /* vazio */ { $$ = criar_no("args", 1, criar_no("eps", 0)); }
    ;

arg_list
    : arg_list VIRGULA expression
        { $$ = criar_no("arg-list", 3, $1, $2, $3); }
    | expression { $$ = criar_no("arg-list", 1, $1); }
    ;

%%

/* Troca trechos do texto padrao do Bison (ingles) por portugues. */
static char *substituir(char *texto, const char *de, const char *para) {
    size_t n_de = strlen(de), n_para = strlen(para), cont = 0;
    for (char *p = texto; (p = strstr(p, de)); p += n_de) cont++;
    char *saida = malloc(strlen(texto) + cont * (n_para > n_de ? n_para - n_de : 0) + 1);
    if (!saida) { perror("Memoria insuficiente"); exit(2); }
    char *w = saida, *p = texto, *achou;
    while ((achou = strstr(p, de))) {
        memcpy(w, p, achou - p); w += achou - p;
        memcpy(w, para, n_para); w += n_para;
        p = achou + n_de;
    }
    strcpy(w, p);
    free(texto);
    return saida;
}

void yyerror(const char *mensagem) {
    /* erro lexico gera erros sintaticos em cascata: so o lexico e mostrado */
    if (erro_lexico) return;
    char *msg = malloc(strlen(mensagem) + 1);
    if (!msg) { perror("Memoria insuficiente"); exit(2); }
    strcpy(msg, mensagem);
    msg = substituir(msg, "syntax error, unexpected ", "token inesperado ");
    msg = substituir(msg, "syntax error", "erro de sintaxe");
    msg = substituir(msg, ", expecting ", ", esperado: ");
    msg = substituir(msg, " or ", " ou ");
    msg = substituir(msg, "end of file", "fim do arquivo");
    erro_registrar(ERR_SINTATICO, yylloc.first_line, yylloc.first_column, "%s", msg);
    free(msg);
}
