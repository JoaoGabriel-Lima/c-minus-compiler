# Item 2 — Analisador sintático C-Minus

O analisador sintático foi desenvolvido com **GNU Bison** (`src/parser.y`), seguindo a gramática do [C-Minus](../BNF/C-Syntax.pdf), e utiliza os tokens do scanner **Flex** (`src/scanner.l`), adaptado da primeira entrega. O scanner original permanece em `scanner-flex/src/`. O analisador verifica a validade sintática e gera a árvore de derivação, sem realizar análise semântica.

## Estrutura

- `src/` — Fontes editáveis: gramática Bison, scanner Flex e código C.
- `build/` — Fontes C gerados por Bison/Flex durante a compilação.
- `bin/` — Executável compilado.
- `exemplos/entrada/` — Dois programas válidos e um com erro sintático.
- `exemplos/saida/` — Saídas correspondentes às três entradas.

## Compilação

Requer **Bison**, **Flex**, `gcc` e `make`. Execute dentro de `parser-c-minus/`:

```bash
make
```

O executável é gerado em `bin/analisador` (`bin/analisador.exe` no Windows).

## Execução

```bash
./bin/analisador exemplos/entrada/EX1_IN_funcoes-vetores.cm
./bin/analisador exemplos/entrada/EX2_IN_condicoes-retorno.cm
./bin/analisador exemplos/entrada/EX3_IN_erro-sintatico.cm
```

Para gerar as saídas reais dos três exemplos, execute `make exemplos` depois de compilar.

O parser mostra a árvore sintática completa quando o programa é válido. Se houver erro, informa linha, coluna e o token ou símbolo esperado. Retorna `0` para código válido, `1` para erro e `2` para falha ao abrir o arquivo ou uso incorreto.

## Exemplos


| Entrada                       | Resultado                                                            |
| ----------------------------- | -------------------------------------------------------------------- |
| `EX1_IN_funcoes-vetores.cm`   | Válido: funções, parâmetros, vetor,`while` e chamada de função |
| `EX2_IN_condicoes-retorno.cm` | Válido: condições,`if/else`, retorno e operações                |
| `EX3_IN_erro-sintatico.cm`    | Inválido: falta`;` na declaração de variável                     |

Cada `EXn_IN` tem sua saída `EXn_OUT` correspondente, gerada pelo comando `make exemplos`.
