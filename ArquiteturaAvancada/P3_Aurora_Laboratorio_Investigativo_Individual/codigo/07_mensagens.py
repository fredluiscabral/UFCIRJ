#!/usr/bin/env python3
"""Processos separados comunicando resultados via filas. NAO e MPI nem cluster real."""
import argparse
import multiprocessing as mp
import time


def bloco(n: int, rank: int, p: int, fila):
    # Divisao de 1..n em p blocos aproximadamente iguais
    inicio = rank * n // p + 1
    fim = (rank + 1) * n // p
    parcela = sum(range(inicio, fim + 1))
    fila.put((rank, inicio, fim, parcela))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('n', nargs='?', type=int, default=2000000)
    ap.add_argument('processos', nargs='?', type=int, default=4)
    a = ap.parse_args()
    if not 1 <= a.n <= 30000000 or not 1 <= a.processos <= 32:
        ap.error('Use 1<=N<=30.000.000 e 1<=processos<=32')
    fila = mp.Queue()
    t = time.perf_counter()
    procs = [mp.Process(target=bloco, args=(a.n,rank,a.processos,fila)) for rank in range(a.processos)]
    for p in procs: p.start()
    partes = [fila.get() for _ in procs]
    for p in procs: p.join()
    tempo = time.perf_counter() - t
    partes.sort()
    total = sum(row[3] for row in partes)
    esperado = a.n*(a.n+1)//2
    for rank, inicio, fim, parcial in partes:
        print(f'Processo {rank}: intervalo=[{inicio},{fim}]; resultado_parcial={parcial}')
    print(f'MENSAGENS; N={a.n}; processos={a.processos}; tempo_total={tempo:.6f} s')
    print(f'Reducao no processo principal: total={total}; esperado={esperado}; OK={total==esperado}')
    print('OBS: multiprocessing local usa processos e comunicacao via fila, nao MPI entre nos.')
    if total != esperado or any(p.exitcode != 0 for p in procs):
        raise SystemExit(2)


if __name__ == '__main__':
    main()
