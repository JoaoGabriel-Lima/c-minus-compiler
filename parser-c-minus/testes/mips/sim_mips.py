#!/usr/bin/env python3
"""Simulador MIPS simples, so com as instrucoes usadas pelo gerador.

Uso: python3 sim_mips.py programa.txt < entrada.txt
"""
import re
import sys

REG = {f"${n}": i for i, n in enumerate(
    "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
    "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split())}
for i in range(32):
    REG[f"${i}"] = i

DATA_BASE = 0x10010000
STACK_TOP = 0x7FFFEFFC
MAX_PASSOS = 50_000_000


def s32(v):
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v & 0x80000000 else v


def falhar(msg):
    sys.stderr.write(f"sim_mips: {msg}\n")
    sys.exit(3)


def montar(texto):
    instrucoes, rotulos, dados = [], {}, {}
    endereco_dado = DATA_BASE
    secao = "text"
    for nlinha, linha in enumerate(texto.splitlines(), 1):
        linha = linha.split("#", 1)[0].strip()
        while True:
            m = re.match(r"^([A-Za-z_][\w.]*)\s*:\s*(.*)$", linha)
            if not m:
                break
            nome, linha = m.group(1), m.group(2).strip()
            rotulos[nome] = endereco_dado if secao == "data" else len(instrucoes)
        if not linha:
            continue
        if linha.startswith("."):
            partes = linha.split(None, 1)
            diretiva, resto = partes[0], (partes[1] if len(partes) > 1 else "")
            if diretiva in (".data", ".text"):
                secao = diretiva[1:]
            elif diretiva == ".word":
                for v in resto.split(","):
                    dados[endereco_dado] = s32(int(v.strip(), 0))
                    endereco_dado += 4
            elif diretiva == ".space":
                endereco_dado += int(resto, 0)
                endereco_dado = (endereco_dado + 3) & ~3
            elif diretiva == ".asciiz":
                s = bytes(resto.strip()[1:-1], "utf-8").decode("unicode_escape") + "\0"
                rotulos.setdefault("__strings__", {})
                for ch in s:
                    dados[("b", endereco_dado)] = ord(ch)
                    endereco_dado += 1
                endereco_dado = (endereco_dado + 3) & ~3
            elif diretiva in (".globl", ".align"):
                pass
            else:
                falhar(f"linha {nlinha}: diretiva nao suportada {diretiva}")
            continue
        op, _, args = linha.partition(" ")
        args = [a.strip() for a in args.split(",")] if args.strip() else []
        instrucoes.append((op, args, nlinha))
    return instrucoes, rotulos, dados


def executar(texto, entrada):
    instrucoes, rotulos, dados = montar(texto)
    r = [0] * 32
    r[REG["$sp"]] = STACK_TOP
    r[REG["$fp"]] = STACK_TOP
    mem = {k: v for k, v in dados.items() if not isinstance(k, tuple)}
    bytes_mem = {k[1]: v for k, v in dados.items() if isinstance(k, tuple)}
    lo = 0
    tokens = entrada.split()
    saida = []
    pc = rotulos.get("main", 0)
    FIM = -1
    r[REG["$ra"]] = FIM

    def reg(nome):
        if nome not in REG:
            falhar(f"registrador invalido {nome}")
        return REG[nome]

    def endereco(arg):
        m = re.match(r"^(-?\d*)\((\$\w+)\)$", arg)
        if not m:
            falhar(f"endereco invalido {arg}")
        desloc = int(m.group(1) or 0)
        end = (r[reg(m.group(2))] + desloc) & 0xFFFFFFFF
        if end % 4:
            falhar(f"acesso desalinhado em 0x{end:08x}")
        return end

    def alvo(nome):
        if nome not in rotulos:
            falhar(f"rotulo indefinido {nome}")
        return rotulos[nome]

    passos = 0
    while 0 <= pc < len(instrucoes):
        passos += 1
        if passos > MAX_PASSOS:
            falhar("limite de passos excedido (laco infinito?)")
        op, a, nlinha = instrucoes[pc]
        prox = pc + 1
        if op == "li":
            r[reg(a[0])] = s32(int(a[1], 0))
        elif op == "la":
            r[reg(a[0])] = alvo(a[1])
        elif op == "move":
            r[reg(a[0])] = r[reg(a[1])]
        elif op == "lw":
            r[reg(a[0])] = mem.get(endereco(a[1]), 0)
        elif op == "sw":
            mem[endereco(a[1])] = r[reg(a[0])]
        elif op in ("addiu", "addi"):
            r[reg(a[0])] = s32(r[reg(a[1])] + int(a[2], 0))
        elif op in ("addu", "add"):
            r[reg(a[0])] = s32(r[reg(a[1])] + r[reg(a[2])])
        elif op in ("subu", "sub"):
            r[reg(a[0])] = s32(r[reg(a[1])] - r[reg(a[2])])
        elif op == "mul":
            r[reg(a[0])] = s32(r[reg(a[1])] * r[reg(a[2])])
        elif op == "div" and len(a) == 2:
            x, y = r[reg(a[0])], r[reg(a[1])]
            if y == 0:
                falhar(f"linha {nlinha}: divisao por zero em tempo de execucao")
            q = abs(x) // abs(y)
            lo = s32(q if (x < 0) == (y < 0) else -q)   # trunca em direcao a zero
        elif op == "mflo":
            r[reg(a[0])] = lo
        elif op == "slt":
            r[reg(a[0])] = int(r[reg(a[1])] < r[reg(a[2])])
        elif op == "sltu":
            r[reg(a[0])] = int((r[reg(a[1])] & 0xFFFFFFFF) < (r[reg(a[2])] & 0xFFFFFFFF))
        elif op == "sltiu":
            r[reg(a[0])] = int((r[reg(a[1])] & 0xFFFFFFFF) < (int(a[2], 0) & 0xFFFFFFFF))
        elif op == "xor":
            r[reg(a[0])] = s32(r[reg(a[1])] ^ r[reg(a[2])])
        elif op == "xori":
            r[reg(a[0])] = s32(r[reg(a[1])] ^ (int(a[2], 0) & 0xFFFF))
        elif op == "sll":
            r[reg(a[0])] = s32(r[reg(a[1])] << int(a[2], 0))
        elif op == "beq":
            if r[reg(a[0])] == r[reg(a[1])]:
                prox = alvo(a[2])
        elif op == "bne":
            if r[reg(a[0])] != r[reg(a[1])]:
                prox = alvo(a[2])
        elif op == "j":
            prox = alvo(a[0])
        elif op == "jal":
            r[REG["$ra"]] = pc + 1
            prox = alvo(a[0])
        elif op == "jr":
            prox = r[reg(a[0])]
            if prox == FIM:
                break
        elif op == "syscall":
            servico = r[REG["$v0"]]
            if servico == 1:
                saida.append(str(r[REG["$a0"]]))
            elif servico == 4:
                end = r[REG["$a0"]]
                while bytes_mem.get(end, 0):
                    saida.append(chr(bytes_mem[end]))
                    end += 1
            elif servico == 5:
                if not tokens:
                    falhar("entrada esgotada (syscall 5)")
                r[REG["$v0"]] = s32(int(tokens.pop(0)))
            elif servico == 10:
                break
            elif servico == 11:
                saida.append(chr(r[REG["$a0"]] & 0xFF))
            else:
                falhar(f"syscall {servico} nao suportada")
        else:
            falhar(f"linha {nlinha}: instrucao nao suportada '{op}'")
        r[0] = 0
        pc = prox
    return "".join(saida)


def main():
    if len(sys.argv) != 2:
        sys.stderr.write("uso: sim_mips.py programa.txt < entrada\n")
        sys.exit(2)
    with open(sys.argv[1], encoding="utf-8") as f:
        texto = f.read()
    entrada = "" if sys.stdin.isatty() else sys.stdin.read()
    sys.stdout.write(executar(texto, entrada))


if __name__ == "__main__":
    main()
