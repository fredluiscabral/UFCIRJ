// P3 Investigativa - Missao 2. Compare tempo de CPU e tempo de relogio.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static double agora(clockid_t tipo) {
    struct timespec ts;
    if (clock_gettime(tipo, &ts) != 0) { perror("clock_gettime"); exit(EXIT_FAILURE); }
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
int main(int argc, char **argv) {
    double alvo = 2.0;
    if (argc > 2) { fprintf(stderr, "Uso: %s [segundos_de_CPU=2]\n", argv[0]); return 1; }
    if (argc == 2) {
        char *fim; errno = 0;
        alvo = strtod(argv[1], &fim);
        if (errno || !*argv[1] || *fim || alvo < 0.1 || alvo > 20.0) {
            fprintf(stderr, "Use segundos de CPU entre 0.1 e 20.0\n"); return 1;
        }
    }
    double ini_wall = agora(CLOCK_MONOTONIC);
    double ini_cpu = agora(CLOCK_PROCESS_CPUTIME_ID);
    volatile unsigned long long acumulador = 0;
    while (agora(CLOCK_PROCESS_CPUTIME_ID) - ini_cpu < alvo) {
        for (int j = 0; j < 2000; j++) acumulador += (unsigned)j + 1;
    }
    double cpu = agora(CLOCK_PROCESS_CPUTIME_ID) - ini_cpu;
    double wall = agora(CLOCK_MONOTONIC) - ini_wall;
    printf("PID=%ld  CPU=%.3f s  Relogio=%.3f s  razao=%.2f  checksum=%llu\n",
           (long)getpid(), cpu, wall, wall / cpu, acumulador);
    return 0;
}
