// P3 Investigativa - Missao 1. Threads compartilham o mesmo espaco de enderecamento.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#define MAX_THREADS 8

static int resultados[MAX_THREADS];
static int n;
static int segundos;
static void *trabalho(void *arg) {
    int id = *(int *)arg;
    resultados[id] = (id + 1) * 10;  // indice exclusivo por thread
    printf("THREAD %d: PID=%ld; resultados[%d]=%d\n",
           id, (long)getpid(), id, resultados[id]);
    fflush(stdout);
    struct timespec ts = { .tv_sec = segundos, .tv_nsec = 0 };
    nanosleep(&ts, NULL);
    return NULL;
}
static int parse(const char *s, int maximo) {
    char *fim = NULL;
    errno = 0; long x = strtol(s, &fim, 10);
    if (errno || !*s || *fim || x < 1 || x > maximo) {
        fprintf(stderr, "Esperado inteiro entre 1 e %d\n", maximo); exit(EXIT_FAILURE);
    }
    return (int)x;
}
int main(int argc, char **argv) {
    if (argc > 3) { fprintf(stderr, "Uso: %s [threads=3] [segundos=4]\n", argv[0]); return 1; }
    n = argc >= 2 ? parse(argv[1], MAX_THREADS) : 3;
    segundos = argc == 3 ? parse(argv[2], 20) : 4;
    pthread_t t[MAX_THREADS];
    int ids[MAX_THREADS];
    printf("PRINCIPAL: PID=%ld\n", (long)getpid()); fflush(stdout);
    int criadas = 0;
    for (int i = 0; i < n; i++) {
        ids[i] = i;
        int e = pthread_create(&t[i], NULL, trabalho, &ids[i]);
        if (e) { fprintf(stderr, "pthread_create: erro %d\n", e); break; }
        criadas++;
    }
    for (int i = 0; i < criadas; i++) pthread_join(t[i], NULL);
    int total = 0;
    for (int i = 0; i < criadas; i++) total += resultados[i];
    printf("PRINCIPAL: soma apos join = %d\n", total);
    return criadas == n ? 0 : 1;
}
