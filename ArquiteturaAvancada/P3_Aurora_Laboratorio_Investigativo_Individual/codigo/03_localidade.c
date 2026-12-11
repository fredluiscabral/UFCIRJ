// Compara percursos de matriz row-major: percorrer linhas vs colunas.
#define _POSIX_C_SOURCE 199309L
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double relogio(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static uint64_t por_linha(const uint32_t *a,int n){uint64_t s=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)s+=a[(size_t)i*n+j];return s;}
static uint64_t por_coluna(const uint32_t *a,int n){uint64_t s=0;for(int j=0;j<n;j++)for(int i=0;i<n;i++)s+=a[(size_t)i*n+j];return s;}
int main(int argc,char **argv){
    int n=argc>1?atoi(argv[1]):2048; if(n<16||n>8192){fprintf(stderr,"Uso: %s N [16..8192]\n",argv[0]);return 1;}
    size_t len=(size_t)n*n; uint32_t *a=malloc(len*sizeof(*a)); if(!a){perror("malloc");return 1;}
    for(size_t i=0;i<len;i++)a[i]=(uint32_t)(i%7);
    volatile uint64_t total=0; double l=1e99,c=1e99;
    for(int rep=0;rep<3;rep++){
        double t=relogio();uint64_t sl=por_linha(a,n);double elapsed=relogio()-t; if(elapsed<l)l=elapsed;
        t=relogio();uint64_t sc=por_coluna(a,n);elapsed=relogio()-t;if(elapsed<c)c=elapsed;
        if(sl!=sc){fprintf(stderr,"Somas divergentes!\n");free(a);return 2;}
        total=sl;
    }
    printf("LOCALIDADE; N=%d; matriz=%.1f MiB; soma=%" PRIu64 "\n",n,(double)(len*sizeof(*a))/(1024*1024),(uint64_t)total);
    printf("Menor tempo por linhas:  %.6f s\n",l);
    printf("Menor tempo por colunas: %.6f s\n",c);
    printf("Razao colunas/linhas: %.3fx\n",c/l);
    puts("Percurso por linhas e contiguo no layout row-major; tempos variam por CPU e cache.");
    free(a);return 0;
}
