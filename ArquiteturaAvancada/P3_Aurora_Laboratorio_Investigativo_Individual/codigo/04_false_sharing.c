// Ilustra false sharing (falso compartilhamento de linhas de cache).
// Cada thread atualiza apenas seu proprio contador atomico: nao existe data race.
#define _POSIX_C_SOURCE 200112L
#include <omp.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

typedef struct { _Atomic uint64_t valor; } Compacto;
typedef struct { _Alignas(64) _Atomic uint64_t valor; } Separado;
int main(int argc,char **argv){
    int p=argc>1?atoi(argv[1]):4;long repeticoes=argc>2?atol(argv[2]):1500000L;
    if(p<1||p>256||repeticoes<1000||repeticoes>50000000L){fprintf(stderr,"Uso: %s threads[1..256] repeticoes\n",argv[0]);return 1;}
    omp_set_dynamic(0); omp_set_num_threads(p);
    Compacto *a=calloc((size_t)p,sizeof(*a));Separado *b=NULL;
    if(posix_memalign((void**)&b,64,(size_t)p*sizeof(*b))!=0||!a||!b){fprintf(stderr,"Falha na alocacao\n");free(a);free(b);return 1;}
    for(int i=0;i<p;i++)atomic_init(&b[i].valor,0);
    double t=omp_get_wtime();
    #pragma omp parallel for schedule(static)
    for(int tid=0;tid<p;tid++)for(long k=0;k<repeticoes;k++)atomic_fetch_add_explicit(&a[tid].valor,1,memory_order_relaxed);
    double tc=omp_get_wtime()-t;
    t=omp_get_wtime();
    #pragma omp parallel for schedule(static)
    for(int tid=0;tid<p;tid++)for(long k=0;k<repeticoes;k++)atomic_fetch_add_explicit(&b[tid].valor,1,memory_order_relaxed);
    double ts=omp_get_wtime()-t;
    uint64_t sc=0,ss=0;
    for(int i=0;i<p;i++){sc+=atomic_load(&a[i].valor);ss+=atomic_load(&b[i].valor);}
    printf("CACHE/COMPARTILHAMENTO; threads=%d; repeticoes=%ld; soma_esperada=%llu\n",p,repeticoes,(unsigned long long)((uint64_t)p*repeticoes));
    printf("Contadores contiguos: %.6f s; soma=%" PRIu64 "\n",tc,sc);
    printf("Contadores separados: %.6f s; soma=%" PRIu64 "\n",ts,ss);
    printf("Razao contiguos/separados: %.3fx\n", tc/ts);
    puts("ATENCAO: tamanho de linha de cache e afinidade importam; 64 bytes e hipotese usual, nao medicao.");
    free(a);free(b);return (sc!=(uint64_t)p*repeticoes||ss!=sc)?2:0;
}
