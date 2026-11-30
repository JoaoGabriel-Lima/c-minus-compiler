### **TCC00289 - COMPILADORES**

Universidade Federal Fluminense

2026.2

**Professora: Flavia Cristina Bernardini**

## Integrantes do grupo

- João Gabriel Lima Marinho — [@JoaoGabriel-Lima](https://github.com/JoaoGabriel-Lima) — <jglimamarinho@id.uff.br>
- Júlia dos Santos Spezani — [@JSpezan](https://github.com/JSpezan) - <juliaspezani@id.uff.br>
- Lucas Miranda — [@zckfw](https://github.com/zckfw) — <mirandalucas@id.uff.br>

## Linguagem e ferramentas

- Linguagem escolhida: C-
- Implementação: C
- Gerador de analisador léxico: Flex
- Gerador de analisador sintático C-Minus: GNU Bison

## Organização dos componentes

Os componentes executáveis seguem o mesmo padrão: fontes editáveis em `src/`, arquivos intermediários ou gerados em `build/` e executáveis em `bin/`. As pastas `build/` e `bin/` são criadas pelo `make` e removidas por `make clean`.

## BNF de referência

A gramática utilizada está no documento [BNF Grammar for C-Minus](BNF/C-Syntax.pdf).

O [relatório do trabalho](relatorio/) reúne todas as etapas: análise léxica, tabela LL(1) do item 1, integração entre Flex e Bison do item 2, análise semântica e geração de código MIPS. A pasta `relatorio/` contém o mesmo projeto LaTeX do Overleaf e o PDF compilado.

## Scanner Manual

### Subconjunto da BNF

Escolhemos as regras 1 a 5, com a regra 3 limitada somente a declarações de variáveis, não incluindo as funções:

```text
1. program          → declaration-list
2. declaration-list → declaration-list declaration | declaration
3. declaration      → var-declaration
4. var-declaration  → type-specifier ID ;
                    | type-specifier ID [ NUM ] ;
5. type-specifier   → int | void
```

Com essas regras, nosso scanner manual terá os seguintes tokens:

- Palavras reservadas: `int` e `void`.
- Identificadores (`ID`): sequências de letras, como `contador`.
- Números (`NUM`): sequências de dígitos, como `10`.
- Símbolos: `;`, `[` e `]`.

### Expressões regulares para os tokens

```text
letra = [a-zA-Z]
dígito = [0-9]

reservadas = int | void
ID = letra letra*
NUM = dígito dígito*
símbolos = ; | \[ | \]
```

No C-, identificadores contêm apenas letras. As palavras `int` e `void` têm prioridade sobre `ID` quando toda sequência lida corresponde a uma delas. A sequência `int` será reconhecida como palavra reservada, e não como identificador.

### AFN

Depois de definir as expressões regulares, construímos os AFNs para os tokens do subconjunto escolhido. Os autômatos foram feitos primeiro no papel e depois passados para o Overleaf.

O desenho no papel foi feito por Júlia Spezani. A revisão e a escrita no Overleaf foram feitas por João Marinho e Lucas Miranda.

O documento completo está disponível em [AFN do scanner](scanner-manual/AFN/AFN.pdf).

#### Identificadores e números

Durante a construção do AFN, discutimos se `int` e `void` deveriam possuir caminhos próprios no autômato. Essa alternativa aumentaria a quantidade de estados e criaria uma sobreposição com o reconhecimento de `ID`, já que palavras como `inteiro` e `voided` também começam com essas sequências, mas devem continuar sendo identificadores. Também seria necessário tratar a prioridade entre os estados finais e garantir que `inteiro` não fosse separado em `int` e `eiro`.

Por isso, decidimos reconhecer primeiro toda sequência de letras como `ID`. Depois da leitura do lexema completo, o scanner verifica se ele corresponde a `int` ou `void` e o classifica como palavra reservada.

Nós decidimos ir por esse caminho depois de verificar que essa abordagem também é apresentada por Kenneth C. Louden em _Compiler Construction: Principles and Practice_, na Seção 2.5.1, páginas 77 e 78. O autor reconhece as palavras reservadas pelo mesmo caminho dos identificadores e faz uma consulta em uma tabela depois da aceitação do lexema

![AFN para identificadores](scanner-manual/AFN/imagens/automato-id.png)

![AFN para números](scanner-manual/AFN/imagens/automato-num.png)

#### Símbolos e espaços em branco

![AFN para ponto e vírgula](scanner-manual/AFN/imagens/automato-ponto-e-virgula.png)

![AFN para abre colchete](scanner-manual/AFN/imagens/automato-abre-colchete.png)

![AFN para fecha colchete](scanner-manual/AFN/imagens/automato-fecha-colchete.png)

![AFN para espaços em branco](scanner-manual/AFN/imagens/automato-branco.png)

#### AFN completo do scanner

O AFN completo reúne os autômatos anteriores a partir de um novo estado inicial, usando transições `ε`.

![AFN completo do scanner](scanner-manual/AFN/imagens/automato-scanner-completo.png)

### AFD

Depois do AFN, fizemos a conversão para o AFD utilizando o método dos `ε`-fechos. Os estados foram analisados na ordem em que apareceram, criando um novo estado para cada conjunto ainda não encontrado.

A AFD no papel foi feito por João Marinho. A escrita no Overleaf foi feita por Lucas Miranda.

O documento completo está disponível em [AFD do scanner](scanner-manual/AFD/AFD.pdf).

#### Cálculo dos ε-fechos

Primeiro calculamos o `ε`-fecho de cada estado do AFN.

![Cálculo dos ε-fechos](scanner-manual/AFD/imagens/e-fechos.png)

#### Construção dos estados

A partir do estado inicial, analisamos as transições de cada classe de caractere e nomeamos os novos conjuntos encontrados.

##### Análise do estado inicial

![Análise do estado A](scanner-manual/AFD/imagens/analise-A.png)

##### Análise do estado B

![Análise do estado B](scanner-manual/AFD/imagens/analise-B.png)

##### Análise do estado C

![Análise do estado C](scanner-manual/AFD/imagens/analise-C.png)

##### Análise do estado D, E e F

![Análise dos estados D, E e F](scanner-manual/AFD/imagens/analise-D-E-F.png)

##### Análise do estado G

![Análise do estado G](scanner-manual/AFD/imagens/analise-G.png)

##### Análise do estado H e I

![Análise dos estados H e I](scanner-manual/AFD/imagens/analise-H-I.png)

#### Estados e transições

Depois de analisar todos os conjuntos, reunimos os estados encontrados e montamos a tabela de transições.

![Estados encontrados no AFD](scanner-manual/AFD/imagens/estados-encontrados.png)

![Tabela de transições do AFD](scanner-manual/AFD/imagens/tabela-transicoes.png)

#### AFD completo

O AFD final reúne as transições que não resultam no conjunto vazio.

![AFD completo do scanner](scanner-manual/AFD/imagens/afd-final.png)

### Minimização do AFD

Depois de construir o AFD, fizemos a minimização para unir os estados que possuem o mesmo comportamento.

A minimização foi feita no papel por João Marinho. A escrita no Overleaf foi feita por Lucas Miranda e revisada por Júlia Spezani.

O documento completo está disponível em [Minimização do AFD](scanner-manual/minimizacao/minimizacao.pdf).

#### AFD utilizado

Partimos da tabela de transições do AFD construído anteriormente.

![Tabela de transições do AFD](scanner-manual/minimizacao/imagens/transicao-afd.png)

#### Partição inicial

Ao definir a partição inicial, observamos que separar somente o estado inicial, que não é final, dos estados finais não funcionaria para o scanner. Os estados de ponto e vírgula, abre colchete e fecha colchete possuem o mesmo comportamento nas transições, mas cada um produz um token diferente. Se eles fossem colocados no mesmo conjunto, poderiam ser unidos durante a minimização.

Por isso, além de separar os estados finais do estado não final, também consideramos o token produzido por cada estado. Os estados `B` e `H` ficaram juntos porque produzem `ID`, enquanto `C` e `I` ficaram juntos porque produzem `NUM`. Os demais estados finais ficaram separados.

![Partição inicial](scanner-manual/minimizacao/imagens/particao-inicial.png)

#### Análise das transições

Analisamos cada conjunto da partição para todas as classes de caracteres. Como os estados de cada conjunto sempre chegam aos mesmos conjuntos, não foi necessário realizar novos splits.

![Primeira parte da análise das transições](scanner-manual/minimizacao/imagens/analise-transicoes-1.png)

![Segunda parte da análise das transições](scanner-manual/minimizacao/imagens/analise-transicoes-2.png)

#### Estados e transições do AFD minimizado

Com a partição final, cada conjunto passou a representar um estado do AFD minimizado.

![Estados minimizados e seus estados de origem](scanner-manual/minimizacao/imagens/estados-minimizados-mapeados.png)

Depois, montamos a nova tabela de transições usando esses estados.

![Tabela de transições do AFD minimizado](scanner-manual/minimizacao/imagens/tabela-transicao.png)

#### AFD minimizado

O AFD original possuía nove estados. Depois da minimização, `B` foi unido a `H` e `C` foi unido a `I`, resultando em sete estados.

![AFD minimizado](scanner-manual/minimizacao/imagens/automato-reduzido.png)

### Implementação do scanner manual

Escrevemos o scanner manual em C no arquivo [scanner.c](scanner-manual/scanner/src/scanner.c). Ele recebe um arquivo `.cm`, lê um caractere de cada vez e percorre os estados do AFD mínimo.

O scanner separa a entrada em tokens e mostra a linha e o lexema de cada um. Seguimos a estrutura mostrada nos slides da aula

#### Estados do scanner

Os estados foram representados por um `enum` em C:

| Estado                  | Uso                                                 |
| ----------------------- | --------------------------------------------------- |
| `ESTADO_INICIAL`        | Decide a transição a partir do caractere lido       |
| `ESTADO_ID`             | Lê uma sequência de letras                          |
| `ESTADO_NUM`            | Lê uma sequência de dígitos                         |
| `ESTADO_PONTO_VIRGULA`  | Reconhece `;`                                       |
| `ESTADO_ABRE_COLCHETE`  | Reconhece `[`                                       |
| `ESTADO_FECHA_COLCHETE` | Reconhece `]`                                       |
| `ESTADO_BRANCO`         | Ignora espaços, tabs e quebras de linha             |
| `ESTADO_ERRO`           | Indica um caractere que não pertence ao subconjunto |
| `ESTADO_FIM`            | Indica que o arquivo terminou                       |

Para cada token, o scanner começa em `ESTADO_INICIAL`. O próximo estado é escolhido dentro de um `switch`, de acordo com o caractere retornado por `fgetc`.

#### Identificadores e palavras reservadas

Quando encontra uma letra, o scanner entra em `ESTADO_ID` e continua lendo enquanto os próximos caracteres também forem letras. O primeiro caractere que não pertence ao identificador é devolvido ao arquivo com `ungetc`, para ser analisado no próximo token.

Depois de formar o lexema, comparamos seu conteúdo com `int` e `void`. Se não for uma dessas palavras reservadas, o token produzido é `ID`. Assim, `int` é reconhecido como palavra reservada, mas `inteiro` continua sendo um identificador.

#### Números, símbolos e espaços

Ao encontrar um dígito, o scanner entra em `ESTADO_NUM` e lê toda a sequência de dígitos. Os símbolos `;`, `[` e `]` possuem estados próprios e são aceitos assim que aparecem

Espaços e tabs são ignorados. A quebra de linha também é ignorada, mas aumenta o contador usado na saída. No final do arquivo, o scanner mostra o token `EOF`

Se um caractere não tiver uma transição no AFD, o scanner mostra um erro com a linha em que ele apareceu. Depois disso, continua lendo o restante do arquivo. Ao final, o programa retorna `1` caso tenha encontrado algum erro e `0` caso a entrada não tenha erros léxicos

#### Compilação e execução

Para compilar:

```bash
make -C scanner-manual/scanner
```

Para executar com um dos arquivos de exemplo:

```bash
./scanner-manual/scanner/bin/scanner scanner-manual/scanner/exemplos/valido.cm
./scanner-manual/scanner/bin/scanner scanner-manual/scanner/exemplos/invalido.cm
```

#### Teste com entrada válida

O arquivo [valido.cm](scanner-manual/scanner/exemplos/valido.cm) contém três declarações reconhecidas pelo subconjunto:

```c
int contador;
int valores[10];
void resultado;
```

O scanner reconhece as palavras reservadas, os identificadores, o número e os símbolos. Como o arquivo possui uma quebra de linha depois da terceira declaração, o `EOF` aparece na linha 4.

![Execução do scanner com a entrada válida](scanner-manual/scanner/imagens/teste-exemplo-valido.png)

#### Teste com entrada inválida

O arquivo [invalido.cm](scanner-manual/scanner/exemplos/invalido.cm) contém os caracteres `@` e `#`, que não fazem parte dos tokens definidos:

```c
int valor@;
void lista[20#];
```

Os dois caracteres geram erros léxicos. O scanner continua a leitura e ainda reconhece os tokens que aparecem depois deles.

![Execução do scanner com a entrada inválida](scanner-manual/scanner/imagens/teste-exemplo-invalido.png)

## Scanner gerado com Flex

Depois do scanner manual, criamos uma segunda versão utilizando o Flex. Essa versão reconhece os tokens da BNF completa e está no arquivo [scanner.l](scanner-flex/src/scanner.l).

O scanner reconhece:

- Palavras reservadas: `else`, `if`, `int`, `return`, `void` e `while`.
- Identificadores formados somente por letras.
- Números formados somente por dígitos.
- Operadores: `+`, `-`, `*`, `/`, `<`, `<=`, `>`, `>=`, `==`, `!=` e `=`.
- Símbolos: `;`, `,`, `(`, `)`, `[`, `]`, `{` e `}`.

Os espaços e comentários entre `/*` e `*/` são ignorados. As quebras de linha continuam sendo contadas dentro dos comentários. Se o arquivo terminar antes de `*/`, o scanner informa a linha em que o comentário começou.

### Compilação e execução

Para gerar o código com o Flex e compilar o scanner:

```bash
make -C scanner-flex
```

Para executar os exemplos completos:

```bash
./scanner-flex/bin/scanner scanner-flex/exemplos/completo-valido.cm
./scanner-flex/bin/scanner scanner-flex/exemplos/completo-invalido.cm
```

### Teste com a BNF completa

O arquivo [completo-valido.cm](scanner-flex/exemplos/completo-valido.cm) possui uma função, declarações, vetor, chamada de função, `while`, `if`, `else`, operações e comentários. O scanner reconhece esses elementos e termina com código `0`.

![Primeira parte da execução do scanner Flex com a entrada válida](scanner-flex/imagens/teste-flex-valido-1.png)

![Segunda parte da execução do scanner Flex com a entrada válida](scanner-flex/imagens/teste-flex-valido-2.png)

O arquivo [completo-invalido.cm](scanner-flex/exemplos/completo-invalido.cm) possui o caractere `@` e um comentário que não foi fechado. O scanner informa os dois erros e termina com código `1`.

![Execução do scanner Flex com a entrada inválida](scanner-flex/imagens/teste-flex-invalido.png)

### Comparação com o scanner manual

Para realizar a comparação, executamos os dois scanners utilizando os mesmos exemplos do subconjunto.

Nos testes com o código válido, os dois scanners produziram os mesmos tokens, lexemas e números de linha.

![Comparação dos scanners com o código válido](scanner-flex/imagens/comparacao-subconjunto-valido.png)

Também executamos os scanners com o exemplo inválido. Os dois identificaram os caracteres `@` e `#` nas mesmas linhas e continuaram reconhecendo os tokens restantes.

![Comparação dos scanners com o código inválido](scanner-flex/imagens/comparacao-subconjunto-invalido.png)

Assim, para os tokens do subconjunto escolhido, o scanner manual e o scanner gerado pelo Flex apresentaram a mesma saída.

## Analisador sintático de expressões

Na segunda parte do trabalho, começamos pela gramática de expressões matemáticas do item 1. Para essa gramática, fizemos um analisador léxico em C, montamos a tabela LL(1) e usamos a tabela para analisar as expressões e montar a árvore sintática. O código está em [parser-expressoes](parser-expressoes/).

Fizemos os dois analisadores de expressões em C, à mão. No item 2, usamos o GNU Bison para construir o analisador sintático de C-Minus, aproveitando as regras do scanner Flex da primeira entrega.

### Analisador léxico (item 1a)

No [lexer.c](parser-expressoes/src/lexer.c), reconhecemos os operadores `+`, `-`, `*`, `/` e `^`, os parênteses e o token `num`. Um `num` pode ser um inteiro, como `4`, ou ter uma parte decimal, como `3.5`. Quando há um ponto, esperamos pelo menos um dígito de cada lado. O analisador guarda a linha e a coluna de cada token e acrescenta `$` no fim da entrada.

### Gramática e tabela LL(1) (item 1b)

Primeiro retiramos a recursão à esquerda de `E` e `T`. Em `F`, as duas alternativas começavam por `P`, então colocamos esse `P` em comum e deixamos a decisão sobre o `^` para `F'`. Depois calculamos os conjuntos Primeiro e Sequência e montamos a tabela. Como cada célula recebeu no máximo uma produção, a gramática transformada é LL(1).

No [relatório da questão 1](parser-expressoes/gramatica/1b/analise-ll1.pdf), mostramos o cálculo dos conjuntos e a tabela com as células de erro. Usamos a mesma numeração das produções no [parser.c](parser-expressoes/src/parser.c) e nos passos da execução. As capturas do terminal estão na seção _Execuções do analisador_ do PDF.

### Análise com pilha e árvore (item 1c)

Começamos com `$` na base da pilha e `E` no topo. Quando o topo é um não terminal, consultamos a tabela usando o próximo token da entrada. Se encontramos uma produção, empilhamos seus símbolos da direita para a esquerda para ler primeiro o que aparece à esquerda. Quando um terminal coincide com o próximo token, retiramos esse terminal da pilha e avançamos na entrada. A expressão é aceita quando tanto o topo quanto o próximo token são `$`.

Por exemplo, em `2.0 + 3`, a execução chega a `E'` no topo da pilha com `+` na entrada. A célula `M[E', +]` aponta para a regra 2 (`E' → + T E'`). No fim da expressão aplicamos a regra 4 (`E' → ε`). Na saída, a produção vazia aparece como `eps`.

```text
  8 | $ E' | + num $ | regra 2
  9 | $ E' T + | + num $ | match +
```

![Árvore de análise de 2.0 + 3, com os números nas folhas e as produções vazias marcadas com ε](parser-expressoes/imagens/arvore-expressao.png)

O [desenho em LaTeX](parser-expressoes/imagens/arvore-expressao.tex) pode ser compilado no Overleaf.

### Compilação e execução

Na raiz do repositório, executamos os exemplos assim.

```bash
make -C parser-expressoes
./parser-expressoes/bin/analisador parser-expressoes/exemplos/entrada/EX1_IN_operacoes-parenteses.exp
./parser-expressoes/bin/analisador parser-expressoes/exemplos/entrada/EX2_IN_potencia-divisao.exp
./parser-expressoes/bin/analisador parser-expressoes/exemplos/entrada/EX3_IN_erro-sintatico.exp
```

Também dá para acompanhar a árvore acima com a mesma expressão pela entrada padrão.

```bash
printf '2.0 + 3\n' | ./parser-expressoes/bin/analisador -
```

Com `--tokens`, vemos só a análise léxica. Com `--sem-passos`, vemos os tokens e o resultado, além da árvore quando a expressão é válida.

### Testes com entradas válidas

No [primeiro exemplo](parser-expressoes/exemplos/entrada/EX1_IN_operacoes-parenteses.exp), usamos `2.0 + 3.5 * (4 - 1)` para mostrar as operações dentro e fora dos parênteses. O [segundo exemplo](parser-expressoes/exemplos/entrada/EX2_IN_potencia-divisao.exp) começa com `2 ^ 3 ^ 2 / 4.5`. Na árvore, o segundo `^` fica no ramo direito do primeiro, seguindo a produção `F' → ^ F`.

Nos dois casos, o programa aceita a expressão, mostra a árvore completa e retorna `0`. As saídas estão em [operações e parênteses](parser-expressoes/exemplos/saida/EX1_OUT_operacoes-parenteses.txt) e [potenciação e divisão](parser-expressoes/exemplos/saida/EX2_OUT_potencia-divisao.txt).

### Teste com entrada inválida

No [terceiro exemplo](parser-expressoes/exemplos/entrada/EX3_IN_erro-sintatico.exp), usamos `2.0 + * 3.0`. O léxico reconhece todos os tokens. Depois de ler o `+`, o sintático tem `T` no topo da pilha e encontra `*` na coluna 7. Como a célula `M[T, *]` está vazia, o programa informa que esperava `num` ou `(` e retorna `1`. A execução está em [saída do erro sintático](parser-expressoes/exemplos/saida/EX3_OUT_erro-sintatico.txt).

![Passo 10: T no topo da pilha e asterisco na entrada levam a uma célula de erro na tabela LL(1)](parser-expressoes/imagens/erro-na-tabela.png)

O [fonte do desenho em LaTeX](parser-expressoes/imagens/erro-na-tabela.tex) pode ser compilado no Overleaf.

## Analisador sintático C-Minus (item 2)

Partimos do scanner Flex da primeira entrega. Antes, cada regra imprimia o nome do token e o lexema. Na versão integrada, a mesma regra devolve o token para o Bison, junto com o nó que representa seu lexema na árvore. Também guardamos a coluna, além da linha, para indicar onde foi encontrado um erro. [Scanner adaptado](parser-c-minus/src/scanner.l)

No Bison, usamos as produções da BNF e montamos a árvore a cada redução. No caso de dois `if` aninhados, ligamos o `else` ao `if` mais próximo. Para reproduzir as execuções abaixo, usamos GNU Bison 3.8, Flex, um compilador C e `make`. [Gramática](parser-c-minus/src/parser.y)

No macOS, o `bison` do sistema é a versão 2.3. Nesse caso, instalamos o 3.8 com `brew install bison` e compilamos com `make -C parser-c-minus BISON=/opt/homebrew/opt/bison/bin/bison`.

```bash
make -C parser-c-minus
./parser-c-minus/bin/analisador parser-c-minus/exemplos/entrada/EX1_IN_funcoes-vetores.cm
./parser-c-minus/bin/analisador parser-c-minus/exemplos/entrada/EX2_IN_condicoes-retorno.cm
./parser-c-minus/bin/analisador parser-c-minus/exemplos/entrada/EX3_IN_erro-sintatico.cm
```

No EX1, a árvore mostra as declarações de função, o vetor e a chamada `soma(i, 1)` dentro do `while`. No EX2, mostra a comparação `x >= y` e os dois ramos do `if/else`. [Saída do EX1](parser-c-minus/exemplos/saida/EX1_OUT_funcoes-vetores.txt) · [Saída do EX2](parser-c-minus/exemplos/saida/EX2_OUT_condicoes-retorno.txt)

No EX3, falta `;` depois de `int valor`. O próximo `valor`, na linha 5, é o ponto em que o parser percebe o erro. Ali, a declaração ainda pode continuar com `[` ou terminar com `;`. [Saída do EX3](parser-c-minus/exemplos/saida/EX3_OUT_erro-sintatico.txt)

## Análise semântica e geração de código MIPS

Sobre a árvore do Bison, a análise semântica monta a tabela de símbolos (pilha de escopos) e verifica declarações, escopos e tipos. Se o programa não tiver erros, o gerador produz código MIPS em `.txt`, que roda no simulador MARS. O executável já compilado para macOS (Apple Silicon) está em [parser-c-minus/bin/analisador](parser-c-minus/bin/analisador). Em Linux ou Windows, basta compilar com `make` ou `build.bat`.

Os programas de teste estão em [exemplos/entrada](parser-c-minus/exemplos/entrada/) e as saídas, junto com os arquivos MIPS, em [exemplos/saida](parser-c-minus/exemplos/saida/).

```bash
make -C parser-c-minus
cd parser-c-minus
./bin/analisador --simbolos --sem-arvore exemplos/entrada/EX4_IN_vetores-escopos.cm
./bin/analisador exemplos/entrada/EX7_IN_erros-semanticos.cm
./bin/analisador -o fatorial.txt exemplos/entrada/EX5_IN_fatorial-recursivo.cm
make teste-mips
```

## Uso de IA

Usamos ferramentas de inteligência artificial para tirar dúvidas de estudo e revisar trechos do código, mantendo com o grupo as decisões de projeto e a implementação:

- **Gemini:** utilizado para entendimento de conceitos e ferramentas em todas as fases, incluindo autômatos e minimização, estados exclusivos do Flex, transformação LL(1), diretivas do GNU Bison, tabela de símbolos por escopo e convenção de registradores do MIPS no MARS.
- **ChatGPT (GPT-6.2) e Codex (GPT-6.2 Terra):** utilizados para revisar trechos específicos de código já escritos pelo grupo, conferir liberação de memória, testar casos de borda no tratamento de erros, ajustar Makefiles e revisar o texto do relatório em LaTeX.

### Prompts da análise léxica

**Prompt 1: Palavras reservadas e minimização do AFD (Gemini)**

```text
No scanner manual de C-, vale mais criar estados separados para int e void no
AFN ou reconhecer tudo como ID e testar depois? E na minimizacao do AFD, posso
separar os estados finais pelo token que cada um produz?
```

**Prompt 2: Revisão do scanner manual e Makefile (ChatGPT / GPT-6.2)**

```text
Revise o scanner-manual/scanner/src/scanner.c e o Makefile. Confere se o
ungetc esta devolvendo certo o delimitador de ID e NUM e se o contador de
linha nao perde nenhuma quebra.
```

**Prompt 3: Comentários e posição no Flex (Gemini)**

```text
Como faco no Flex para ignorar comentarios /* ... */ de varias linhas e
mostrar a linha e coluna de onde ele comecou se o arquivo acabar sem fechar?
```

### Prompts da análise sintática

**Prompt 4: Transformação da gramática de expressões (Gemini)**

```text
Na gramatica de expressoes com potencia ^ associativa a direita, como tirar a
recursao a esquerda de E e T e fatorar F -> P ^ F | P sem perder a
associatividade do ^?
```

**Prompt 5: Revisão de decimais no léxico de expressões (Codex / GPT-6.2 Terra)**

```text
Da uma olhada na funcao tokenize de parser-expressoes/src/lexer.c. Ve se
numeros como 3.5 passam direito e se entradas quebradas tipo "3." dao erro na
coluna certa.
```

**Prompt 6: Revisão do parser LL(1) (Codex / GPT-6.2 Terra)**

```text
Revise o parser-expressoes/src/parser.c. Confere se a ordem em que eu empilho
os simbolos da producao esta certa e se falta dar free em algum no quando da
erro sintatico.
```

**Prompt 7: Conflito do if/else e árvore no Bison (Gemini)**

```text
No GNU Bison, como resolver o conflito shift/reduce do if/else da BNF de C-
para ligar o else ao if mais proximo, e qual e um jeito simples de montar a
arvore com numero variavel de filhos em C?
```

**Prompt 8: Revisão do Bison e Makefile no macOS (ChatGPT / GPT-6.2)**

```text
O make deu erro na regra "&:" no macOS e o bison do sistema nao reconhece
"%define parse.error detailed". Tambem quero liberar os nos da arvore em
yylval se o parse falhar. O que preciso ajustar no Makefile e no parser.y?
```

### Prompts da análise semântica e geração de código MIPS

**Prompt 9: Tabela de símbolos e verificação de tipos (Gemini)**

```text
Em C-Minus, qual e o jeito mais simples de organizar a tabela de simbolos com
escopo global e local para inserir, verificar e remover identificadores em
blocos aninhados?
```

**Prompt 10: Convenção MIPS para o simulador MARS (Gemini)**

```text
Para gerar codigo MIPS em .txt e rodar no MARS, como estruturar as secoes
.data e .text e quais registradores ($t, $a, $v, $sp, $ra) usar em chamadas
de funcao e vetores?
```
