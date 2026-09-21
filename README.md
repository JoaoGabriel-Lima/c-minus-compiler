# C-Minus | Compilador em C

**TCC00289 - COMPILADORES**  
Universidade Federal Fluminense  
2026.2  
**Professora: Flavia Cristina Bernardini**

## Integrantes do grupo

- João Gabriel Lima Marinho — [@JoaoGabriel-Lima](https://github.com/JoaoGabriel-Lima) — <jglimamarinho@id.uff.br>
- Júlia dos Santos Spezani — [@JSpezan](https://github.com/JSpezan) - <juliaspezani@id.uff.br>
- Lucas Miranda — [@miranda-cs](https://github.com/miranda-cs) — <mirandalucas@id.uff.br>

## Linguagem e ferramentas

- Linguagem escolhida: C-
- Implementação: C
- Gerador de analisador léxico: Flex

## BNF de referência

A gramática utilizada está no documento [BNF Grammar for C-Minus](BNF/C-Syntax.pdf).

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

Escrevemos o scanner manual em C no arquivo [scanner.c](scanner-manual/scanner/scanner.c). Ele recebe um arquivo `.cm`, lê um caractere de cada vez e percorre os estados do AFD mínimo.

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
./scanner-manual/scanner/scanner scanner-manual/scanner/exemplos/valido.cm
./scanner-manual/scanner/scanner scanner-manual/scanner/exemplos/invalido.cm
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

Depois do scanner manual, criamos uma segunda versão utilizando o Flex. Essa versão reconhece os tokens da BNF completa e está no arquivo [scanner.l](scanner-flex/scanner.l).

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
./scanner-flex/scanner scanner-flex/exemplos/completo-valido.cm
./scanner-flex/scanner scanner-flex/exemplos/completo-invalido.cm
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

### Uso de IA

Utilizamos o gemini apenas para configurar corretamente os Makefiles do projeto e auxiliar no entendimento da estrutura do Flex. O grupo se reuniu remotamente para discutir a implementação do scanner manual, a construção do AFN e do AFD, a minimização do AFD e a implementação do scanner com Flex
