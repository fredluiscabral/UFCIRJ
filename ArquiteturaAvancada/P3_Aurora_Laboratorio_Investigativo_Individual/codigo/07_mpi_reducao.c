// Extensao opcional: compilacao mpicc; execucao mpirun -np 4 ./07_mpi_reducao 2000000
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
int main(int argc,char **argv){
    MPI_Init(&argc,&argv);
    int rank,p;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&p);
    uint64_t n=argc>1?strtoull(argv[1],NULL,10):2000000ULL;
    if(n<1||n>30000000ULL){if(!rank)fprintf(stderr,"Uso: %s N[1..30000000]\n",argv[0]);MPI_Abort(MPI_COMM_WORLD,1);}
    uint64_t inicio=((uint64_t)rank*n)/p+1,fim=((uint64_t)(rank+1)*n)/p;
    uint64_t local=0,total=0;
    MPI_Barrier(MPI_COMM_WORLD);double t=MPI_Wtime();
    for(uint64_t i=inicio;i<=fim;i++)local+=i;
    MPI_Reduce(&local,&total,1,MPI_UINT64_T,MPI_SUM,0,MPI_COMM_WORLD);
    double tempo=MPI_Wtime()-t;
    double max_t=0.0;MPI_Reduce(&tempo,&max_t,1,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);
    if(rank==0){uint64_t esperado=n*(n+1)/2;
        printf("MPI; N=%" PRIu64 "; processos=%d; tempo_max=%.6f s; total=%" PRIu64 "; esperado=%" PRIu64 "; OK=%s\n",n,p,max_t,total,esperado,total==esperado?"SIM":"NAO");
    }
    MPI_Finalize();return 0;
}
