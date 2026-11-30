#ifndef ERROS_H
#define ERROS_H

/* Erros de todas as fases. Avisos nao impedem a compilacao. */
typedef enum { ERR_LEXICO, ERR_SINTATICO, ERR_SEMANTICO, AVISO_SEMANTICO } TipoErro;

void erros_iniciar(const char *arquivo, const char *fonte);
void erro_registrar(TipoErro tipo, int linha, int coluna, const char *fmt, ...);
int  erros_total(void);
int  erros_do_tipo(TipoErro tipo);
void erros_imprimir(void);
void erros_liberar(void);

#endif
