// P3 Investigativa - Missao 4. Semaforo contador: hangares limitados.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <omp.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static int inteiro(const char *s, int min, int max) {
    char *fim; errno = 0; long x = strtol(s, &fim, 10);
    if (errno || !*s || *fim || x < min || x > max) {
        fprintf(stderr, "Parametro invalido: %s\n", s); exit(1);
    }
    return (int)x;
}
int main(int argc, char **argv) {
    if (argc > 3) { fprintf(stderr, "Uso: %s [vagas=2] [robos=6]\n",argv[0]); return 1; }
    int vagas = argc >= 2 ? inteiro(argv[1],1,8) : 2;
    int robos = argc == 3 ? inteiro(argv[2],1,12) : 6;
    sem_t sem;
    if (sem_init(&sem, 0, (unsigned)vagas)) { perror("sem_init"); return 1; }
    omp_set_dynamic(0);
    int dentro = 0, maximo = 0;
    double t0 = omp_get_wtime();
    #pragma omp parallel num_threads(robos) shared(sem,dentro,maximo)
    {
        int id = omp_get_thread_num();
        int r;
        do { r = sem_wait(&sem); } while (r < 0 && errno == EINTR);
        if (r < 0) { perror("sem_wait"); abort(); }
        #pragma omp critical(contagem)
        {
            dentro++;
            if (dentro > maximo) maximo = dentro;
            printf("Robo %d ENTROU: ocupacao=%d\n", id, dentro);
        }
        struct timespec pausa = { .tv_sec = 0, .tv_nsec = 250000000L };
        nanosleep(&pausa, NULL);
        #pragma omp critical(contagem)
        {
            dentro--;
            printf("Robo %d SAIU: ocupacao=%d\n", id, dentro);
        }
        sem_post(&sem);
    }
    printf("Capacidade=%d; robos=%d; ocupacao maxima=%d; tempo=%.3f s\n",
           vagas, robos, maximo, omp_get_wtime() - t0);
    sem_destroy(&sem);
    return 0;
}
