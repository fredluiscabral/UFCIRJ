#!/usr/bin/env bash
# Demonstração inicial; alunos devem VARIAR parametros e registrar os resultados.
set -euo pipefail
cd "$(dirname "$0")"
make all
printf '\n========== PIPELINE =========\n'
python3 01_pipeline.py --forwarding sim --reordenar nao
python3 01_pipeline.py --forwarding sim --reordenar sim
printf '\n========== ILP =========\n'
./02_ilp 2000000
printf '\n========== LOCALIDADE =========\n'
./03_localidade 1024
printf '\n========== CACHE COMPARTILHADA =========\n'
./04_false_sharing 2 250000
printf '\n========== SIMD =========\n'
./05_simd_auto 1000000
./05_simd_sem 1000000
printf '\n========== OPENMP =========\n'
./06_openmp 4000000 1
./06_openmp 4000000 2
printf '\n========== MENSAGENS =========\n'
python3 07_mensagens.py 100000 2
printf '\n========== DADOS DO SD-II =========\n'
python3 08_analise_sdii.py
printf '\n=== FIM: exemplos curtos concluidos. Rode os experimentos completos do PDF. ===\n'
