// P3 Investigativa - Missao 4. 'sem' possui corrida INTENCIONAL, para estudo.
#include <errno.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int inteiro(const char *s, int min, int max) {
    char *fim; errno = 0; long x = strtol(s, &fim, 10);
    if (errno || !*s || *fim || x < min || x > max) {
        fprintf(stderr, "Parametro invalido: %s\n", s); exit(1);
    }
    return (int)x;
}
int main(int argc, char **argv) {
    if (argc != 4 || (strcmp(argv[1], "sem") && strcmp(argv[1], "critical") &&
                      strcmp(argv[1], "atomic") && strcmp(argv[1], "reduction"))) {
        fprintf(stderr, "Uso: %s sem|critical|atomic|reduction THREADS REPETICOES\n", argv[0]);
        return 1;
    }
    int n = inteiro(argv[2],1,16);
    int rep = inteiro(argv[3],1,2000000);
    omp_set_dynamic(0);
    long long contador = 0;
    double inicio = omp_get_wtime();
    if (!strcmp(argv[1], "reduction")) {
        #pragma omp parallel num_threads(n) reduction(+:contador)
        {
            for (int j = 0; j < rep; j++) contador++;
        }
    } else if (!strcmp(argv[1], "critical")) {
        #pragma omp parallel num_threads(n) shared(contador)
        {
            for (int j = 0; j < rep; j++) {
                #pragma omp critical
                { contador++; }
            }
        }
    } else if (!strcmp(argv[1], "atomic")) {
        #pragma omp parallel num_threads(n) shared(contador)
        {
            for (int j = 0; j < rep; j++) {
                #pragma omp atomic
                contador++;
            }
        }
    } else {
        #pragma omp parallel num_threads(n) shared(contador)
        {
            for (int j = 0; j < rep; j++) {
                // Corrida INTENCIONAL: comportamento indefinido em C/OpenMP.
                contador++;
            }
        }
    }
    double elapsed = omp_get_wtime() - inicio;
    printf("modo=%s; threads=%d; repeticoes/thread=%d\n", argv[1], n, rep);
    printf("esperado=%lld; observado=%lld; tempo=%.6f s\n",
           (long long)n * rep, contador, elapsed);
    return 0;
}
