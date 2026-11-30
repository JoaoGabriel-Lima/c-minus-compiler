# Compilador C-Minus

Adaptamos o scanner Flex da primeira entrega para devolver os tokens ao Bison. Ao receber cada token, o parser usa a gramática do C- para verificar o programa e montar a árvore de análise. Depois, a análise semântica confere escopos e tipos e, se não houver erros, o gerador produz o código MIPS em um arquivo `.txt`. O [relatório](../relatorio/) mostra como ligamos os componentes. [Gramática de referência](../BNF/C-Syntax.pdf)

## Estrutura

- `src/` — Fontes editáveis: scanner Flex, gramática Bison, árvore, erros, tabela de símbolos, análise semântica e gerador MIPS.
- `build/` — Fontes C gerados por Bison/Flex durante a compilação.
- `bin/` — Executável compilado.
- `exemplos/entrada/` — Programas válidos e inválidos.
- `exemplos/saida/` — Saídas do compilador (`EXn_OUT_*.txt`) e código MIPS dos programas válidos (`EXn_MIPS_*.txt`).
- `testes/mips/` — Teste do código MIPS gerado.

## Compilação

Usamos **GNU Bison 3.8**, **Flex**, `gcc` e `make`. Na pasta `parser-c-minus/`, execute:

```bash
make
```

No macOS, o `bison` do sistema é a versão 2.3. Instale o 3.8 (`brew install bison`) e indique o caminho:

```bash
make BISON=/opt/homebrew/opt/bison/bin/bison
```

No Windows, `build.bat` compila com MinGW e WinFlexBison portáteis, e `testar.bat` roda os exemplos.

## Execução

```bash
./bin/analisador [--tipos] [--simbolos] [--sem-arvore] [--sem-mips] [-o saida.txt] programa.cm
```

| Opção | Efeito |
| --- | --- |
| `--simbolos` | Mostra a tabela de símbolos de cada escopo ao sair dele |
| `--tipos` | Mostra a árvore com o tipo calculado em cada expressão |
| `--sem-arvore` | Não imprime a árvore sintática |
| `--sem-mips` | Só analisa, sem gerar o MIPS |
| `-o arquivo` | Nome do arquivo MIPS (padrão: `<nome-do-fonte>.txt` na pasta atual) |

Códigos de saída: `0` programa válido, `1` erro de compilação (léxico, sintático ou semântico), `2` uso incorreto ou falha ao abrir arquivo.

Para gerar as saídas de todos os exemplos:

```bash
make exemplos
```

Para executar o MIPS dos exemplos válidos e conferir as saídas:

```bash
make teste-mips
```

## Análise semântica e MIPS

A tabela de símbolos é uma pilha de escopos, com uma lista encadeada de símbolos em cada escopo. A análise semântica confere declarações, escopos, tipos, chamadas de função e `return`, e lista todos os erros encontrados. Se o programa for válido, o gerador percorre a árvore em pós-ordem e grava o código MIPS em `.txt`.

Para executar no MARS, abra o `.txt` gerado, clique em **Assemble** e depois em **Go**.

## Exemplos

| Entrada | O que mostramos | Saída |
| --- | --- | --- |
| [EX1](exemplos/entrada/EX1_IN_funcoes-vetores.cm) | Funções, vetor, `while` e chamada | [Válido](exemplos/saida/EX1_OUT_funcoes-vetores.txt) · [MIPS](exemplos/saida/EX1_MIPS_funcoes-vetores.txt) |
| [EX2](exemplos/entrada/EX2_IN_condicoes-retorno.cm) | Comparações, `if/else` e retorno | [Válido](exemplos/saida/EX2_OUT_condicoes-retorno.txt) · [MIPS](exemplos/saida/EX2_MIPS_condicoes-retorno.txt) |
| [EX3](exemplos/entrada/EX3_IN_erro-sintatico.cm) | Falta `;` depois de `int valor` | [Inválido](exemplos/saida/EX3_OUT_erro-sintatico.txt) |
| [EX4](exemplos/entrada/EX4_IN_vetores-escopos.cm) | Global, vetor como parâmetro e escopos aninhados (imprime `20`) | [Válido](exemplos/saida/EX4_OUT_vetores-escopos.txt) · [MIPS](exemplos/saida/EX4_MIPS_vetores-escopos.txt) |
| [EX5](exemplos/entrada/EX5_IN_fatorial-recursivo.cm) | Recursão com `input`/`output` (entrada `5` → `120`) | [Válido](exemplos/saida/EX5_OUT_fatorial-recursivo.txt) · [MIPS](exemplos/saida/EX5_MIPS_fatorial-recursivo.txt) |
| [EX6](exemplos/entrada/EX6_IN_erro-lexico.cm) | Caractere inválido `@` | [Inválido](exemplos/saida/EX6_OUT_erro-lexico.txt) |
| [EX7](exemplos/entrada/EX7_IN_erros-semanticos.cm) | 16 erros de declaração, escopo e tipo | [Inválido](exemplos/saida/EX7_OUT_erros-semanticos.txt) |
| [EX8](exemplos/entrada/EX8_IN_erros-declaracao-chamadas.cm) | Vetor de tamanho 0, parâmetro `void` e chamadas inválidas | [Inválido](exemplos/saida/EX8_OUT_erros-declaracao-chamadas.txt) |
| [EX9](exemplos/entrada/EX9_IN_sem-main.cm) | Programa sem `main` | [Inválido](exemplos/saida/EX9_OUT_sem-main.txt) |
| [EX10](exemplos/entrada/EX10_IN_fibonacci.cm) | Fibonacci recursivo de 0 a 10 | [Válido](exemplos/saida/EX10_OUT_fibonacci.txt) · [MIPS](exemplos/saida/EX10_MIPS_fibonacci.txt) |
| [EX11](exemplos/entrada/EX11_IN_ordenacao-vetor.cm) | Bubble sort em vetor global e local (lê 6 números) | [Válido](exemplos/saida/EX11_OUT_ordenacao-vetor.txt) · [MIPS](exemplos/saida/EX11_MIPS_ordenacao-vetor.txt) |
| [EX12](exemplos/entrada/EX12_IN_operadores.cm) | Todos os operadores aritméticos e relacionais | [Válido](exemplos/saida/EX12_OUT_operadores.txt) · [MIPS](exemplos/saida/EX12_MIPS_operadores.txt) |
| [EX13](exemplos/entrada/EX13_IN_constantes-aviso.cm) | Dobra de constantes e aviso de código inalcançável | [Válido com avisos](exemplos/saida/EX13_OUT_constantes-aviso.txt) · [MIPS](exemplos/saida/EX13_MIPS_constantes-aviso.txt) |
| [EX14](exemplos/entrada/EX14_IN_divisao-por-zero.cm) | Divisão por constante zero e número fora de 32 bits | [Inválido](exemplos/saida/EX14_OUT_divisao-por-zero.txt) |
