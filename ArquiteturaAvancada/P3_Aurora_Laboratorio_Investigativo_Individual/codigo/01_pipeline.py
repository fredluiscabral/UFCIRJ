#!/usr/bin/env python3
"""Modelo DIDATICO de despacho em um pipeline de 5 estagios.
Nao representa tempos nem hazards de uma CPU RISC-V real.
"""
import argparse

BASE = [
    ("I1", "lw   t0, 0(a0)", ("a0",), "t0", "load"),
    ("I2", "add  t1, t0, a1", ("t0", "a1"), "t1", "alu"),
    ("I3", "sub  t2, t1, a2", ("t1", "a2"), "t2", "alu"),
    ("I4", "addi t3, a3, 5", ("a3",), "t3", "alu"),
    ("I5", "beq  t2, zero, alerta", ("t2",), None, "branch"),
]


def simular(forwarding: bool, reordenar: bool, desvio: bool):
    inst = list(BASE)
    if reordenar:
        item = inst.pop(3)
        inst.insert(1, item)  # move instrução independente entre lw e consumidora
    prontidao = {}  # ciclo mais cedo para emitir uma instrução consumidora
    proximo = 1
    linhas = []
    bolhas = 0
    for nome, codigo, reads, write, kind in inst:
        inicio = proximo
        for reg in reads:
            inicio = max(inicio, prontidao.get(reg, 1))
        bolhas += inicio - proximo
        linhas.append((nome, codigo, inicio, inicio-proximo))
        if write:
            # Hipotese modelada: ALU pode alimentar a proxima instrucao com
            # forwarding; load precisa de uma bolha; sem forwarding, aguarda WB.
            prontidao[write] = inicio + (2 if kind == "load" else 1) if forwarding else inicio + 4
        proximo = inicio + 1
    drenagem = 4  # do ultimo despacho ate concluir os estagios restantes
    penalidade_desvio = 2 if desvio else 0  # custo hipotetico de branch tomado
    ciclos = linhas[-1][2] + drenagem + penalidade_desvio
    return linhas, bolhas, penalidade_desvio, ciclos


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--forwarding', choices=['sim', 'nao'], default='sim')
    p.add_argument('--reordenar', choices=['sim', 'nao'], default='nao')
    p.add_argument('--desvio', choices=['sim', 'nao'], default='nao')
    a = p.parse_args()
    rows, bolhas, pen, ciclos = simular(a.forwarding == 'sim', a.reordenar == 'sim', a.desvio == 'sim')
    print('MODELO DIDATICO: despacho de 1 instrucao por ciclo; pipeline IF/ID/EX/MEM/WB.')
    print('Hipoteses: ALU pronta no ciclo seguinte com forwarding; load em 2 ciclos;')
    print('sem forwarding, consumidor so emite 4 ciclos apos produtor; desvio tomado custa +2.')
    print(f'forwarding={a.forwarding}, reordenar={a.reordenar}, desvio_tomado={a.desvio}')
    print(f'{"Instr":5} {"Instrucao":30} {"Despacho":>8} {"Bolhas antes":>13}')
    for nome, codigo, ciclo, espera in rows:
        print(f'{nome:5} {codigo:30} {ciclo:8d} {espera:13d}')
    print(f'Bolhas de dados: {bolhas}; penalidade de desvio: {pen}; ciclos estimados: {ciclos}')
    print('ATENCAO: nao e simulador ciclo-a-ciclo de silicio real; compare CENARIOS, nao CPUs.')


if __name__ == '__main__':
    main()
