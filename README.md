# C-Minus | Compilador em C

**TCC00289 - COMPILADORES**  
Universidade Federal Fluminense  
2026.2  
**Professora: Flavia Cristina Bernardini**

## Integrantes do grupo

- João Gabriel Lima Marinho — [@JoaoGabriel-Lima](https://github.com/JoaoGabriel-Lima) — jglimamarinho@id.uff.br
- Lucas Miranda — [@miranda-cs](https://github.com/miranda-cs) — mirandalucas@id.uff.br
- Júlia dos Santos Spezani — [@JSpezan](https://github.com/JSpezan) - juliaspezani@id.uff.br

## Linguagem e ferramentas

- Linguagem escolhida: C-
- Implementação: C
- Gerador de analisador léxico: Flex

## BNF de referência

A gramática utilizada está no documento [BNF Grammar for C-Minus](BNF/C-Syntax.pdf).

## Scanner Manual

### Subconjunto da BNF

Escolhemos as regras 1 a 5, com a regra 3 restrita a declarações de variáveis:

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

As palavras `int` e `void` são reconhecidas inicialmente como `ID` e classificadas como palavras reservadas depois da leitura do lexema completo.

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

### Minimização do AFD
