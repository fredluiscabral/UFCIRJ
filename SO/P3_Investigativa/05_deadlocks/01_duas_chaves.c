// P3 Investigativa - Missao 5. Em modo 'risco', o deadlock e intencional.
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;
static pthread_barrier_t encontro;
static int modo_risco;

static void *trabalho(void *arg) {
    int id = *(int *)arg;
    pthread_mutex_t *primeiro = (modo_risco && id == 1) ? &B : &A;
    pthread_mutex_t *segundo = (modo_risco && id == 1) ? &A : &B;
    printf("T%d: adquiriu a primeira chave? aguardando...\n", id);
    fflush(stdout);
    pthread_mutex_lock(primeiro);
    printf("T%d: primeira chave adquirida.\n", id);
    fflush(stdout);
    if (modo_risco) pthread_barrier_wait(&encontro);
    printf("T%d: tentando obter a segunda chave...\n", id);
    fflush(stdout);
    pthread_mutex_lock(segundo);
    printf("T%d: conseguiu as duas chaves e terminou o trabalho.\n", id);
    fflush(stdout);
    pthread_mutex_unlock(segundo);
    pthread_mutex_unlock(primeiro);
    return NULL;
}
int main(int argc, char **argv) {
    if (argc != 2 || (strcmp(argv[1],"risco") && strcmp(argv[1],"ordem"))) {
        fprintf(stderr,"Uso: %s risco|ordem\n", argv[0]); return 1;
    }
    modo_risco = !strcmp(argv[1],"risco");
    if (pthread_barrier_init(&encontro,NULL,2)) { fprintf(stderr,"Falha na barreira\n"); return 1; }
    pthread_t t[2]; int ids[2] = {0,1};
    for (int i=0;i<2;i++) {
        if (pthread_create(&t[i],NULL,trabalho,&ids[i])) { fprintf(stderr,"Falha criando thread\n"); return 1; }
    }
    for (int i=0;i<2;i++) pthread_join(t[i],NULL);
    pthread_barrier_destroy(&encontro);
    pthread_mutex_destroy(&A); pthread_mutex_destroy(&B);
    printf("Programa terminou.\n");
    return 0;
}
