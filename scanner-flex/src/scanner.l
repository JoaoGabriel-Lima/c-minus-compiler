%option noyywrap yylineno noinput nounput
%x COMENTARIO

%{
#include <stdio.h>

int erro = 0;
int inicio_comentario = 0;

void token(int linha, const char *tipo, const char *lexema)
{
    printf("Linha %d: %-15s %s\n", linha, tipo, lexema);
}
%}

LETRA       [a-zA-Z]
DIGITO      [0-9]
BRANCO      [ \t\r]+

%%

"else"      { token(yylineno, "ELSE", yytext); }
"if"        { token(yylineno, "IF", yytext); }
"int"       { token(yylineno, "INT", yytext); }
"return"    { token(yylineno, "RETURN", yytext); }
"void"      { token(yylineno, "VOID", yytext); }
"while"     { token(yylineno, "WHILE", yytext); }

{LETRA}+    { token(yylineno, "ID", yytext); }
{DIGITO}+   { token(yylineno, "NUM", yytext); }

"/*"        { inicio_comentario = yylineno; BEGIN(COMENTARIO); }
<COMENTARIO>"*/"    { BEGIN(INITIAL); }
<COMENTARIO>\n      { }
<COMENTARIO>.       { }
<COMENTARIO><<EOF>> {
    printf("Linha %d: comentario nao fechado\n", inicio_comentario);
    token(yylineno, "EOF", "");
    erro = 1;
    return 0;
}

"<="        { token(yylineno, "MENOR_IGUAL", yytext); }
">="        { token(yylineno, "MAIOR_IGUAL", yytext); }
"=="        { token(yylineno, "IGUAL", yytext); }
"!="        { token(yylineno, "DIFERENTE", yytext); }
"+"         { token(yylineno, "MAIS", yytext); }
"-"         { token(yylineno, "MENOS", yytext); }
"*"         { token(yylineno, "MULTIPLICACAO", yytext); }
"/"         { token(yylineno, "DIVISAO", yytext); }
"<"         { token(yylineno, "MENOR", yytext); }
">"         { token(yylineno, "MAIOR", yytext); }
"="         { token(yylineno, "ATRIBUICAO", yytext); }
";"         { token(yylineno, "PONTO_VIRGULA", yytext); }
","         { token(yylineno, "VIRGULA", yytext); }
"("         { token(yylineno, "ABRE_PARENTESE", yytext); }
")"         { token(yylineno, "FECHA_PARENTESE", yytext); }
"["         { token(yylineno, "ABRE_COLCHETE", yytext); }
"]"         { token(yylineno, "FECHA_COLCHETE", yytext); }
"{"         { token(yylineno, "ABRE_CHAVE", yytext); }
"}"         { token(yylineno, "FECHA_CHAVE", yytext); }

{BRANCO}    { }
\n          { }

. {
    printf("Linha %d: caractere invalido '%s'\n", yylineno, yytext);
    erro = 1;
}

<<EOF>> {
    token(yylineno, "EOF", "");
    return 0;
}

%%

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Abra com um arquivo .cm: %s <arquivo.cm>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL) {
        printf("Nao foi possivel abrir o arquivo\n");
        return 1;
    }

    yylex();
    fclose(yyin);
    return erro;
}
