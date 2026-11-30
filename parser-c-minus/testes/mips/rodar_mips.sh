#!/bin/sh
# Compila os exemplos validos, executa o MIPS gerado e compara com a saida esperada.
# Uso: sh testes/mips/rodar_mips.sh bin/analisador

COMPILADOR=${1:-bin/analisador}
PASTA=$(dirname "$0")
TMP=${TMPDIR:-/tmp}/teste-mips-$$
mkdir -p "$TMP"
falhas=0

# caso <exemplo> <entrada> <saida esperada>
caso() {
    fonte="exemplos/entrada/$1.cm"
    mips="$TMP/$1.txt"
    if ! "$COMPILADOR" --sem-arvore -o "$mips" "$fonte" > "$TMP/log" 2>&1; then
        echo "FALHOU  $1 (nao compilou)"; cat "$TMP/log"; falhas=$((falhas + 1)); return
    fi
    obtido=$(printf '%s\n' "$2" | python3 "$PASTA/sim_mips.py" "$mips" | tr '\n' ' ' | sed 's/ *$//')
    if [ "$obtido" = "$3" ]; then
        echo "OK      $1  ->  $obtido"
    else
        echo "FALHOU  $1"; echo "   esperado: $3"; echo "   obtido:   $obtido"
        falhas=$((falhas + 1))
    fi
}

caso EX1_IN_funcoes-vetores     ""             ""
caso EX2_IN_condicoes-retorno   ""             ""
caso EX4_IN_vetores-escopos     ""             "20"
caso EX5_IN_fatorial-recursivo  "5"            "120"
caso EX10_IN_fibonacci          ""             "0 1 1 2 3 5 8 13 21 34 55"
caso EX11_IN_ordenacao-vetor    "8 2 5 -1 9 0" "-1 0 2 5 8 9 1 3 7 9"
caso EX12_IN_operadores         ""             "10 4 -4 21 2 -3 -3 0 1 1 0 1 0 1 0 14 20 3 10 1"
caso EX13_IN_constantes-aviso   ""             "20 9 180"

if [ "$falhas" -eq 0 ]; then
    echo "Todos os programas MIPS produziram a saida esperada."
else
    echo "$falhas caso(s) falharam."
fi
exit "$falhas"
