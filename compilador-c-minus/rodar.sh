#!/bin/sh
# ok_*.cm devem compilar (codigo de saida 0); erro_*.cm devem ser rejeitados (1).
falhas=0
for f in testes/ok_*.cm; do
    ./cminus "$f" >/dev/null 2>&1; r=$?
    if [ $r -eq 0 ]; then echo "PASSOU  $f"; else echo "FALHOU  $f (saida $r)"; falhas=$((falhas+1)); fi
done
for f in testes/erro_*.cm; do
    ./cminus "$f" >/dev/null 2>&1; r=$?
    if [ $r -eq 1 ]; then echo "PASSOU  $f (rejeitado)"; else echo "FALHOU  $f (saida $r)"; falhas=$((falhas+1)); fi
done
exit $falhas
