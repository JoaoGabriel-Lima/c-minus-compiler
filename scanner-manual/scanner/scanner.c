#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_LEXEMA 100

typedef enum {
    ESTADO_INICIAL,
    ESTADO_ID,
    ESTADO_NUM,
    ESTADO_PONTO_VIRGULA,
    ESTADO_ABRE_COLCHETE,
    ESTADO_FECHA_COLCHETE,
    ESTADO_BRANCO,
    ESTADO_ERRO,
    ESTADO_FIM
} Estado;

void mostrar_token(int linha, const char *token, const char *lexema)
{
    printf("Linha %d: %-15s %s\n", linha, token, lexema);
}

int main(int argc, char *argv[])
{
    FILE *arquivo;
    int caractere = 0;
    int linha = 1;
    int teve_erro = 0;
    int fim = 0;

    if (argc != 2) {
        printf("Abra com um arquivo .cm: %s <arquivo.cm>\n", argv[0]);
        return 1;
    }

    arquivo = fopen(argv[1], "r");

    if (arquivo == NULL) {
        printf("Nao foi possivel abrir o arquivo\n");
        return 1;
    }

    while (!fim) {
        Estado estado = ESTADO_INICIAL;
        char lexema[MAX_LEXEMA];
        int posicao = 0;
        int terminou_token = 0;
        int linha_token = linha;

        while (!terminou_token) {
            caractere = fgetc(arquivo);

            switch (estado) {
            case ESTADO_INICIAL:
                linha_token = linha;

                if (caractere == EOF) {
                    estado = ESTADO_FIM;
                    terminou_token = 1;
                } else if (isalpha((unsigned char)caractere)) {
                    lexema[posicao++] = (char)caractere;
                    estado = ESTADO_ID;
                } else if (isdigit((unsigned char)caractere)) {
                    lexema[posicao++] = (char)caractere;
                    estado = ESTADO_NUM;
                } else if (caractere == ';') {
                    estado = ESTADO_PONTO_VIRGULA;
                    terminou_token = 1;
                } else if (caractere == '[') {
                    estado = ESTADO_ABRE_COLCHETE;
                    terminou_token = 1;
                } else if (caractere == ']') {
                    estado = ESTADO_FECHA_COLCHETE;
                    terminou_token = 1;
                } else if (isspace((unsigned char)caractere)) {
                    if (caractere == '\n') {
                        linha++;
                    }
                    estado = ESTADO_BRANCO;
                } else {
                    estado = ESTADO_ERRO;
                    terminou_token = 1;
                }
                break;

            case ESTADO_ID:
                if (caractere != EOF &&
                    isalpha((unsigned char)caractere)) {
                    if (posicao == MAX_LEXEMA - 1) {
                        printf("Linha %d: identificador muito grande\n",
                               linha_token);
                        fclose(arquivo);
                        return 1;
                    }
                    lexema[posicao++] = (char)caractere;
                } else {
                    lexema[posicao] = '\0';
                    if (caractere != EOF) {
                        ungetc(caractere, arquivo);
                    }
                    terminou_token = 1;
                }
                break;

            case ESTADO_NUM:
                if (caractere != EOF &&
                    isdigit((unsigned char)caractere)) {
                    if (posicao == MAX_LEXEMA - 1) {
                        printf("Linha %d: numero muito grande\n", linha_token);
                        fclose(arquivo);
                        return 1;
                    }
                    lexema[posicao++] = (char)caractere;
                } else {
                    lexema[posicao] = '\0';
                    if (caractere != EOF) {
                        ungetc(caractere, arquivo);
                    }
                    terminou_token = 1;
                }
                break;

            case ESTADO_BRANCO:
                if (caractere == EOF) {
                    estado = ESTADO_FIM;
                    terminou_token = 1;
                } else if (isspace((unsigned char)caractere)) {
                    if (caractere == '\n') {
                        linha++;
                    }
                } else {
                    ungetc(caractere, arquivo);
                    estado = ESTADO_INICIAL;
                }
                break;

            default:
                terminou_token = 1;
            }
        }

        switch (estado) {
        case ESTADO_ID:
            if (strcmp(lexema, "int") == 0) {
                mostrar_token(linha_token, "INT", lexema);
            } else if (strcmp(lexema, "void") == 0) {
                mostrar_token(linha_token, "VOID", lexema);
            } else {
                mostrar_token(linha_token, "ID", lexema);
            }
            break;
        case ESTADO_NUM:
            mostrar_token(linha_token, "NUM", lexema);
            break;
        case ESTADO_PONTO_VIRGULA:
            mostrar_token(linha_token, "PONTO_VIRGULA", ";");
            break;
        case ESTADO_ABRE_COLCHETE:
            mostrar_token(linha_token, "ABRE_COLCHETE", "[");
            break;
        case ESTADO_FECHA_COLCHETE:
            mostrar_token(linha_token, "FECHA_COLCHETE", "]");
            break;
        case ESTADO_ERRO:
            printf("Linha %d: caractere invalido '%c'\n",
                   linha_token,
                   caractere);
            teve_erro = 1;
            break;
        case ESTADO_FIM:
            mostrar_token(linha, "EOF", "");
            fim = 1;
            break;
        default:
            break;
        }
    }

    fclose(arquivo);
    return teve_erro;
}
