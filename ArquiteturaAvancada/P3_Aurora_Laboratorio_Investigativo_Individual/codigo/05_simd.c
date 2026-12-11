// Compilar como 05_simd_auto e 05_simd_sem, com/sem autovetorizacao.
#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

static double agora(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (double)t.tv_sec+t.tv_nsec*1e-9;}
__attribute__((noinline)) static void independente(const float * restrict a,const float * restrict b,float * restrict c,size_t n){
    for(size_t i=0;i<n;i++)c[i]=2.0f*a[i]+b[i];
}
__attribute__((noinline)) static void prefixo(const float * restrict a,float * restrict c,size_t n){
    if(n==0)return;
    c[0]=a[0];
    for(size_t i=1;i<n;i++)c[i]=c[i-1]+a[i];
}
int main(int argc,char **argv){
    size_t n=argc>1?(size_t)atoll(argv[1]):4000000;
    if(n<64||n>20000000){fprintf(stderr,"Uso: %s elementos[64..20000000]\n",argv[0]);return 1;}
    float *a=NULL,*b=NULL,*c=NULL;
    if(posix_memalign((void**)&a,64,n*sizeof(float))||posix_memalign((void**)&b,64,n*sizeof(float))||posix_memalign((void**)&c,64,n*sizeof(float))){fprintf(stderr,"Falha alocacao\n");return 1;}
    for(size_t i=0;i<n;i++){a[i]=1.0f+(float)(i%8)*0.125f;b[i]=(float)(i%5)*0.25f;}
    double min_ind=1e99,min_pref=1e99;volatile float testemunha=0.0f;
    for(int rep=0;rep<5;rep++){
        double t=agora();independente(a,b,c,n);double d=agora()-t;if(d<min_ind)min_ind=d;
        testemunha+=c[n/2];
        t=agora();prefixo(a,c,n);d=agora()-t;if(d<min_pref)min_pref=d;
        testemunha+=c[n-1];
    }
    printf("SIMD; N=%zu; repeticoes=5; testemunha=%.4f\n",n,(float)testemunha);
    printf("Filtro independente: %.6f s (minimo)\n",min_ind);
    printf("Soma prefixada:       %.6f s (minimo)\n",min_pref);
    puts("Compare executaveis auto/sem; NAO use tempo do prefixo como referencia direta do filtro.");
    free(a);free(b);free(c);return 0;
}
