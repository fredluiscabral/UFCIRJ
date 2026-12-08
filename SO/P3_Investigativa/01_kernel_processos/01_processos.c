// P3 Investigativa - Missao 1. Linux/POSIX.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int numero(const char *s, int minimo, int maximo) {
    char *fim = NULL;
    errno = 0;
    long n = strtol(s, &fim, 10);
    if (errno || !s[0] || *fim || n < minimo || n > maximo) {
        fprintf(stderr, "Valor invalido: %s (use %d a %d)\n", s, minimo, maximo);
        exit(EXIT_FAILURE);
    }
    return (int)n;
}

int main(int argc, char **argv) {
    if (argc > 3) {
        fprintf(stderr, "Uso: %s [filhos=3] [segundos=4]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = argc >= 2 ? numero(argv[1], 1, 8) : 3;
    int segundos = argc == 3 ? numero(argv[2], 1, 20) : 4;
    int saldo = 100;
    printf("PAI: PID=%ld, PPID=%ld, saldo=%d\n", (long)getpid(), (long)getppid(), saldo);
    fflush(stdout);  // evita repetir texto armazenado no buffer apos fork()

    for (int i = 0; i < n; i++) {
        pid_t filho = fork();
        if (filho < 0) { perror("fork"); return EXIT_FAILURE; }
        if (filho == 0) {
            saldo += (i + 1) * 10;
            printf("FILHO %d: PID=%ld, PPID=%ld, saldo=%d\n",
                   i, (long)getpid(), (long)getppid(), saldo);
            fflush(stdout);
            sleep((unsigned)segundos);
            _exit(0);
        }
    }
    printf("PAI: filhos iniciados. Inspecione com 'ps' enquanto aguardam.\n");
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        int estado;
        if (wait(&estado) < 0) { perror("wait"); return EXIT_FAILURE; }
    }
    printf("PAI: todos finalizaram; saldo final do pai=%d\n", saldo);
    return 0;
}
