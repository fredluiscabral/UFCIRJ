// Integracao numerica de pi com reducao OpenMP: strong scaling com N fixo.
#define _POSIX_C_SOURCE 199309L
#include <omp.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
    long long n=argc>1?atoll(argv[1]):20000000LL;
    int p=argc>2?atoi(argv[2]):4;
    if(n<1000||n>500000000LL||p<1||p>256){fprintf(stderr,"Uso: %s iteracoes threads\n",argv[0]);return 1;}
    omp_set_dynamic(0); omp_set_num_threads(p);
    double passo=1.0/(double)n, soma=0.0;
    double t=omp_get_wtime();
    #pragma omp parallel for schedule(static) reduction(+:soma)
    for(long long i=0;i<n;i++){
        double x=((double)i+0.5)*passo;
        soma+=4.0/(1.0+x*x);
    }
    double tempo=omp_get_wtime()-t;
    printf("OPENMP; iteracoes=%lld; threads_solicitadas=%d; pi=%.12f; erro=%.3g; tempo=%.6f s\n",
        n,p,soma*passo,fabs(soma*passo-3.141592653589793),tempo);
    return 0;
}
