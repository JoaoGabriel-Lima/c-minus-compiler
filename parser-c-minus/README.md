# Item 2 — Analisador sintático C-Minus

Adaptamos o scanner Flex da primeira entrega para devolver os tokens ao Bison. Ao receber cada token, o parser usa a gramática do C- para verificar o programa e montar a árvore de análise. O [relatório](../relatorio/relatorio-compiladores.pdf) mostra como ligamos os dois componentes. [Gramática de referência](../BNF/C-Syntax.pdf)

## Estrutura

- `src/` — Fontes editáveis: gramática Bison, scanner Flex e código C.
- `build/` — Fontes C gerados por Bison/Flex durante a compilação.
- `bin/` — Executável compilado.
- `exemplos/entrada/` — Dois programas válidos e um com erro sintático.
- `exemplos/saida/` — Saídas correspondentes às três entradas.

## Compilação

Usamos **GNU Bison 3.8**, **Flex**, `gcc` e `make`. Na pasta `parser-c-minus/`, execute o comando abaixo.

```bash
make
```

O executável é gerado em `bin/analisador` (`bin/analisador.exe` no Windows).

Se houver mais de uma versão do Bison instalada, indique qual usar com `make BISON=/caminho/para/bison`.

## Execução

```bash
./bin/analisador exemplos/entrada/EX1_IN_funcoes-vetores.cm
./bin/analisador exemplos/entrada/EX2_IN_condicoes-retorno.cm
./bin/analisador exemplos/entrada/EX3_IN_erro-sintatico.cm
```

Para gerar as saídas reais dos três exemplos, execute `make exemplos` depois de compilar.

Para um programa válido, o parser imprime a árvore e retorna `0`. Ao encontrar um erro léxico ou sintático, indica a linha e a coluna, rejeita a entrada e retorna `1`. Em caso de uso incorreto ou falha ao abrir o arquivo, retorna `2`.

## Exemplos

| Entrada | O que mostramos | Saída |
| --- | --- | --- |
| [EX1](exemplos/entrada/EX1_IN_funcoes-vetores.cm) | Funções, vetor, `while` e chamada | [Válido](exemplos/saida/EX1_OUT_funcoes-vetores.txt) |
| [EX2](exemplos/entrada/EX2_IN_condicoes-retorno.cm) | Comparações, `if/else` e retorno | [Válido](exemplos/saida/EX2_OUT_condicoes-retorno.txt) |
| [EX3](exemplos/entrada/EX3_IN_erro-sintatico.cm) | Falta `;` depois de `int valor` | [Inválido](exemplos/saida/EX3_OUT_erro-sintatico.txt) |
