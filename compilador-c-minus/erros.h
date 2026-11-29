#ifndef ERROS_H
#define ERROS_H

/* Modulo unico de tratamento de erros: todas as fases (lexica, sintatica e
   semantica) registram seus erros aqui, e a impressao e padronizada. */

typedef enum { ERR_LEXICO, ERR_SINTATICO, ERR_SEMANTICO } TipoErro;

/* 'fonte' deve ser o texto completo do arquivo (terminado em '\0') e ficar
   valido ate erros_liberar(); e usado para mostrar a linha com o erro. */
void erros_iniciar(const char *arquivo, const char *fonte);
void erro_registrar(TipoErro tipo, int linha, int coluna, const char *fmt, ...);
int  erros_total(void);
int  erros_do_tipo(TipoErro tipo);
void erros_imprimir(void);   /* imprime todos (stderr) e o resumo */
void erros_liberar(void);

#endif
