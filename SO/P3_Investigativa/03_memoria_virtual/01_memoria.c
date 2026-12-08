// P3 Investigativa - Missao 3. Reservar memoria nao e o mesmo que tocar as paginas.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

static void retrato(const char *fase) {
    FILE *f = fopen("/proc/self/status", "r");
    char linha[256];
    printf("\n[%s]\n", fase);
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            if (!strncmp(linha, "VmSize:", 7) || !strncmp(linha, "VmRSS:", 6))
                fputs(linha, stdout);
        }
        fclose(f);
    }
    struct rusage ru;
    if (!getrusage(RUSAGE_SELF, &ru))
        printf("Faltas menores=%ld; faltas maiores=%ld\n", ru.ru_minflt, ru.ru_majflt);
}
int main(int argc, char **argv) {
    long mib = 32;
    if (argc > 2) { fprintf(stderr, "Uso: %s [MiB=32; limite=128]\n", argv[0]); return 1; }
    if (argc == 2) {
        char *fim; errno = 0; mib = strtol(argv[1], &fim, 10);
        if (errno || !*argv[1] || *fim || mib < 1 || mib > 128) {
            fprintf(stderr, "Use valor inteiro de 1 a 128 MiB\n"); return 1;
        }
    }
    long pag = sysconf(_SC_PAGESIZE);
    if (pag <= 0) { fprintf(stderr, "Pagina invalida\n"); return 1; }
    size_t bytes = (size_t)mib * 1024u * 1024u;
    printf("PID=%ld; solicitado=%ld MiB; pagina=%ld bytes\n", (long)getpid(), mib, pag);
    retrato("antes de malloc");
    volatile unsigned char *p = malloc(bytes);
    if (!p) { perror("malloc"); return 1; }
    retrato("depois de malloc, sem acessar paginas");
    for (size_t i = 0; i < bytes; i += (size_t)pag) p[i] = (unsigned char)(i / (size_t)pag);
    p[bytes-1] = 1;
    retrato("depois de escrever em cada pagina");
    unsigned long soma = 0;
    for (size_t i = 0; i < bytes; i += (size_t)pag) soma += p[i];
    printf("Soma de verificacao=%lu\n", soma);
    free((void *)p);
    return 0;
}
