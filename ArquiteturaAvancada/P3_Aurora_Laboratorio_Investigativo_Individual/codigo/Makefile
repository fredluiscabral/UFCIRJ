CC = gcc
CFLAGS = -O3 -Wall -Wextra -std=c11
.PHONY: all clean mpi simd help
all: 02_ilp 03_localidade 04_false_sharing 05_simd_auto 05_simd_sem 06_openmp
02_ilp: 02_ilp.c
	$(CC) $(CFLAGS) -fno-tree-vectorize -ffp-contract=off -D_POSIX_C_SOURCE=199309L -o $@ $< -lm
03_localidade: 03_localidade.c
	$(CC) $(CFLAGS) -fno-tree-vectorize -o $@ $<
04_false_sharing: 04_false_sharing.c
	$(CC) $(CFLAGS) -fopenmp -o $@ $<
05_simd_auto: 05_simd.c
	$(CC) $(CFLAGS) -ftree-vectorize -ffp-contract=off -o $@ $< -lm
05_simd_sem: 05_simd.c
	$(CC) $(CFLAGS) -fno-tree-vectorize -ffp-contract=off -o $@ $< -lm
06_openmp: 06_openmp.c
	$(CC) $(CFLAGS) -fopenmp -o $@ $< -lm
mpi:
	@if command -v mpicc >/dev/null 2>&1; then mpicc -O3 -Wall -Wextra -o 07_mpi_reducao 07_mpi_reducao.c; else echo 'mpicc nao encontrado. Experimento MPI opcional; use 07_mensagens.py.'; fi
simd: 05_simd_auto 05_simd_sem
	@echo 'Para ver relatorio de vetorizacao: gcc -O3 -ftree-vectorize -fopt-info-vec-optimized -c 05_simd.c -o /tmp/p3_simd.o'
help:
	@echo 'make: compila os codigos C; make mpi: opcional MPI; make clean: remove binarios'
clean:
	rm -f 02_ilp 03_localidade 04_false_sharing 05_simd_auto 05_simd_sem 06_openmp 07_mpi_reducao
