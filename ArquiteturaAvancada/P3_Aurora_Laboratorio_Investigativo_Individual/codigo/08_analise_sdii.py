#!/usr/bin/env python3
"""Calcula comparacoes reproduciveis sobre MEDICOES HISTORICAS do SD-II."""
import csv
from pathlib import Path

DADOS = Path(__file__).resolve().parent.parent / 'dados'


def ler(nome):
    with (DADOS / nome).open(newline='', encoding='utf8') as f:
        return list(csv.DictReader(f))


def main():
    a = ler('medicoes_SDII.csv')
    b = ler('blocos_H100.csv')
    print('=== DECISAO OPENMP 96 threads x CUDA H100 (job 829508) ===')
    print('N    OpenMP_mediana  CUDA_kernel  CUDA_com_copias  Razao(OpenMP/CUDA_total)')
    for r in a:
        op = float(r['openmp_96_mediana_ms'])
        c = float(r['cuda_com_copias_ms'])
        k = float(r['cuda_kernel_ms'])
        print(f'{r["matriz"]:>4} {op:>14.6f} {k:>12.6f} {c:>15.6f} {op/c:>20.3f}x')
    print('\n=== GEOMETRIA DOS BLOCOS (job 829730; kernel apenas) ===')
    base = next(float(r['mediana_ms']) for r in b if r['bloco_x']=='16' and r['bloco_y']=='16')
    for r in b:
        med = float(r['mediana_ms'])
        print(f'{r["bloco_x"]}x{r["bloco_y"]}: mediana={med:.6f} ms; aceleracao versus 16x16={base/med:.3f}x')
    print('\nLIMITACAO: OpenMP possui 5 repeticoes; CUDA original 1; bloco 30.')
    print('Comparar essas estatisticas nao equivale a medir todos os metodos no mesmo ensaio.')


if __name__ == '__main__':
    main()
