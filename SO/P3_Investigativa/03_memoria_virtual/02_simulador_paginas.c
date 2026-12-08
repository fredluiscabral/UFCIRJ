// P3 Investigativa - Missao 3. Simula FIFO e LRU (nao altera a memoria real do SO).
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REFERENCIAS 100
#define MAX_QUADROS 12
static const char *padrao = "1,2,3,4,1,2,5,1,2,3,4,5";
static int interpretar(const char *entrada, int *refs) {
    size_t tamanho = strlen(entrada);
    if (tamanho == 0 || tamanho > 399) return -1;
    char *s = malloc(tamanho + 1);
    if (!s) return -1;
    memcpy(s, entrada, tamanho + 1);
    int n = 0;
    char *tok = strtok(s, ",");
    while (tok) {
        if (n == MAX_REFERENCIAS) { free(s); return -1; }
        while (isspace((unsigned char)*tok)) tok++;
        char *fim = NULL;
        long v = strtol(tok, &fim, 10);
        while (fim && isspace((unsigned char)*fim)) fim++;
        if (!*tok || !fim || *fim || v < 0 || v > 999) { free(s); return -1; }
        refs[n++] = (int)v;
        tok = strtok(NULL, ",");
    }
    free(s);
    return n;
}
int main(int argc, char **argv) {
    if (argc < 3 || argc > 4 || (strcmp(argv[1],"fifo") && strcmp(argv[1],"lru"))) {
        fprintf(stderr, "Uso: %s fifo|lru QUADROS [referencias_ex.:1,2,3]\n", argv[0]);
        return 1;
    }
    char *fim = NULL;
    long nquadros = strtol(argv[2], &fim, 10);
    if (!*argv[2] || *fim || nquadros < 1 || nquadros > MAX_QUADROS) {
        fprintf(stderr, "QUADROS: 1 a %d\n", MAX_QUADROS); return 1;
    }
    int refs[MAX_REFERENCIAS];
    int n = interpretar(argc == 4 ? argv[3] : padrao, refs);
    if (n <= 0) { fprintf(stderr, "Referencias invalidas\n"); return 1; }
    int quadros[MAX_QUADROS];
    int ultimo_uso[MAX_QUADROS];
    for (int j = 0; j < nquadros; j++) { quadros[j] = -1; ultimo_uso[j] = -1; }
    int ponteiro_fifo = 0, falhas = 0;
    printf("Politica=%s, quadros=%ld, referencias=%d\n", argv[1], nquadros, n);
    for (int i = 0; i < n; i++) {
        int pos = -1;
        for (int j = 0; j < nquadros; j++) if (quadros[j] == refs[i]) pos = j;
        int falta = pos < 0;
        if (falta) {
            falhas++;
            for (int j = 0; j < nquadros; j++) {
                if (quadros[j] < 0) { pos = j; break; }
            }
            if (pos < 0) {
                if (!strcmp(argv[1], "fifo")) {
                    pos = ponteiro_fifo;
                } else {
                    pos = 0;
                    for (int j = 1; j < nquadros; j++)
                        if (ultimo_uso[j] < ultimo_uso[pos]) pos = j;
                }
            }
            quadros[pos] = refs[i];
            if (!strcmp(argv[1], "fifo")) ponteiro_fifo = (pos + 1) % (int)nquadros;
        }
        ultimo_uso[pos] = i;
        printf("referencia=%3d  %-5s  quadros=[", refs[i], falta ? "FALTA" : "ACERTO");
        for (int j = 0; j < nquadros; j++) {
            if (j) putchar(' ');
            if (quadros[j] < 0) putchar('-'); else printf("%d",quadros[j]);
        }
        printf("]\n");
    }
    printf("TOTAL: %d faltas em %d referencias\n", falhas, n);
    return 0;
}
