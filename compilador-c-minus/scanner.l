/* Scanner da entrega 1 adaptado para retornar tokens ao GNU Bison.
   As regras de reconhecimento seguem scanner-flex/src/scanner.l. */
%option noyywrap noinput nounput
%x COMENTARIO

%{
#include <stdio.h>
#include "parser.tab.h"
#include "erros.h"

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
#define TOKEN(T) do { yylval.no = criar_token(#T, yytext, yylloc.first_line, yylloc.first_column); return T; } while (0)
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
    erro_registrar(ERR_LEXICO, linha_comentario, coluna_comentario,
                   "comentario nao fechado (iniciado aqui)");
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
    unsigned char c = (unsigned char)yytext[0];
    if (c >= 32 && c < 127)
        erro_registrar(ERR_LEXICO, yylloc.first_line, yylloc.first_column,
                       "caractere invalido '%c'", c);
    else
        erro_registrar(ERR_LEXICO, yylloc.first_line, yylloc.first_column,
                       "caractere invalido (byte 0x%02X)", c);
    erro_lexico = 1;
    return INVALIDO;
}

<<EOF>> {
    yylloc.first_line = yylloc.last_line = linha;
    yylloc.first_column = yylloc.last_column = coluna;
    return 0;
}

%%
