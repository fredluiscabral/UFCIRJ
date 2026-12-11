// Mesmo NUMERO de atualizacoes aritmeticas; cadeias de dependencia diferentes.
// gcc -O3 -fno-tree-vectorize -ffp-contract=off -std=c11 -o 02_ilp 02_ilp.c -lm
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double relogio(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + 1e-9 * t.tv_nsec;
}

__attribute__((noinline)) static double cadeia_longa(long passos) {
    double a = 1.0;
    for (long i = 0; i < 4*passos; ++i) a = a*1.000000003 + 0.00000011;
    return a;
}

__attribute__((noinline)) static double quatro_cadeias(long passos) {
    double a=1.0, b=2.0, c=3.0, d=4.0;
    for (long i=0; i<passos; ++i) {
        a = a*1.000000003 + 0.00000011;
        b = b*1.000000003 + 0.00000011;
        c = c*1.000000003 + 0.00000011;
        d = d*1.000000003 + 0.00000011;
    }
    return a+b+c+d;
}

int main(int argc, char **argv) {
    long passos = argc>1 ? atol(argv[1]) : 12000000;
    if (passos < 1000 || passos>100000000L) { fprintf(stderr, "Uso: %s passos [1000..100000000]\n", argv[0]); return 1; }
    double a, b, t0, t1, t2;
    t0=relogio(); a=cadeia_longa(passos); t1=relogio();
    b=quatro_cadeias(passos); t2=relogio();
    printf("ILP; passos=%ld; operacoes_de_atualizacao=%ld por versao\n", passos, 4*passos);
    printf("Cadeia unica:   %.6f s; valor=%.6f\n", t1-t0, a);
    printf("Quatro cadeias: %.6f s; valor=%.6f\n", t2-t1, b);
    printf("Razao de tempos: %.3fx\n", (t2-t1)>0?(t1-t0)/(t2-t1):0.0);
    puts("IMPORTANTE: as saidas numericas NAO devem coincidir: estruturas de dependencia distintas.");
    puts("O teste nao conta instrucoes emitidas nem mede diretamente o ROB; e um indicio de ILP.");
    return 0;
}
