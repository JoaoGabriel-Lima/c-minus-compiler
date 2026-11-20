# Item 1 — Analisador de Expressões

Nesta parte do trabalho, começamos pelas expressões matemáticas. Primeiro separamos a entrada em tokens. Depois usamos a tabela LL(1) e a pilha para decidir as produções e montar a árvore. O passo a passo está no [README principal](../README.md#analisador-sintático-de-expressões).

## Estrutura

- `src/` — Código-fonte do analisador léxico e sintático.
- `build/` — Arquivos-objeto gerados durante a compilação.
- `bin/` — Executável compilado.
- `gramatica/1b/` — Resolução LL(1), tabela preditiva e PDF.
- `exemplos/entrada/` — Expressões utilizadas nos testes.
- `exemplos/saida/` — Saídas correspondentes às entradas.
- `Makefile` — Compilação e limpeza.

## Compilação

Na pasta `parser-expressoes/`, execute:

```bash
make
```

## Execução

```bash
./bin/analisador exemplos/entrada/EX1_IN_operacoes-parenteses.exp
```

O analisador exibe os tokens, os passos da análise LL(1), o resultado e, para expressões válidas, a árvore sintática completa.

## Exemplos

| Exemplo | Descrição | Resultado |
|---------|-----------|-----------|
| [EX1](exemplos/entrada/EX1_IN_operacoes-parenteses.exp) | Operações e parênteses | [Válido](exemplos/saida/EX1_OUT_operacoes-parenteses.txt) |
| [EX2](exemplos/entrada/EX2_IN_potencia-divisao.exp) | Potenciação e divisão | [Válido](exemplos/saida/EX2_OUT_potencia-divisao.txt) |
| [EX3](exemplos/entrada/EX3_IN_erro-sintatico.exp) | Erro sintático | [Inválido](exemplos/saida/EX3_OUT_erro-sintatico.txt) |

Cada arquivo `EXn_IN` em `exemplos/entrada/` possui sua saída correspondente `EXn_OUT` em `exemplos/saida/`.
