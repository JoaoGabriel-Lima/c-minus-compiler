/* Scanner da entrega 1 adaptado para retornar tokens ao GNU Bison.
   As regras de reconhecimento seguem scanner-flex/src/scanner.l. */
%option noyywrap noinput nounput
%x COMENTARIO

%{
#include <stdio.h>
#include "parser.tab.h"

int erro_lexico = 0;
static int linha = 1, coluna = 1;
static int linha_comentario, coluna_comentario;

static void atualizar_posicao(const char *texto, int tamanho) {
    yylloc.first_line = linha;
    yylloc.first_column = coluna;
    for (int i = 0; i < tamanho; i++) {
        if (texto[i] == '\n') {
            linha++;
            coluna = 1;
        } else {
            coluna++;
        }
    }
    yylloc.last_line = linha;
    yylloc.last_column = coluna - 1;
}

#define YY_USER_ACTION atualizar_posicao(yytext, yyleng);
#define TOKEN(T) do { yylval.no = criar_token(#T, yytext, yylloc.first_line); return T; } while (0)
%}

LETRA       [a-zA-Z]
DIGITO      [0-9]
BRANCO      [ \t\r]+

%%

"else"      { TOKEN(ELSE); }
"if"        { TOKEN(IF); }
"int"       { TOKEN(INT); }
"return"    { TOKEN(RETURN); }
"void"      { TOKEN(VOID); }
"while"     { TOKEN(WHILE); }

{LETRA}+    { TOKEN(ID); }
{DIGITO}+   { TOKEN(NUM); }

"/*"        { linha_comentario = yylloc.first_line;
              coluna_comentario = yylloc.first_column; BEGIN(COMENTARIO); }
<COMENTARIO>"*/"    { BEGIN(INITIAL); }
<COMENTARIO>\n      { }
<COMENTARIO>.       { }
<COMENTARIO><<EOF>> {
    fprintf(stderr, "Erro lexico na linha %d, coluna %d: comentario nao fechado.\n",
            linha_comentario, coluna_comentario);
    erro_lexico = 1;
    return INVALIDO;
}

"<="        { TOKEN(MENOR_IGUAL); }
">="        { TOKEN(MAIOR_IGUAL); }
"=="        { TOKEN(IGUAL); }
"!="        { TOKEN(DIFERENTE); }
"+"         { TOKEN(MAIS); }
"-"         { TOKEN(MENOS); }
"*"         { TOKEN(MULTIPLICACAO); }
"/"         { TOKEN(DIVISAO); }
"<"         { TOKEN(MENOR); }
">"         { TOKEN(MAIOR); }
"="         { TOKEN(ATRIBUICAO); }
";"         { TOKEN(PONTO_VIRGULA); }
","         { TOKEN(VIRGULA); }
"("         { TOKEN(ABRE_PARENTESE); }
")"         { TOKEN(FECHA_PARENTESE); }
"["         { TOKEN(ABRE_COLCHETE); }
"]"         { TOKEN(FECHA_COLCHETE); }
"{"         { TOKEN(ABRE_CHAVE); }
"}"         { TOKEN(FECHA_CHAVE); }

{BRANCO}    { }
\n          { }

. {
    fprintf(stderr, "Erro lexico na linha %d, coluna %d: caractere invalido '%s'.\n",
            yylloc.first_line, yylloc.first_column, yytext);
    erro_lexico = 1;
    return INVALIDO;
}

<<EOF>> {
    yylloc.first_line = yylloc.last_line = linha;
    yylloc.first_column = yylloc.last_column = coluna;
    return 0;
}

%%
