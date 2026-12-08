// P3 Investigativa - Missao 5. Um unico tipo de recurso; 3 processos.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#define N 3
static const int alocacao_inicial[N] = {3,2,2};
static const int maximo[N] = {7,4,5};
static const int disponiveis_iniciais = 3;

static int seguro(const int aloc[N], int disponiveis) {
    int terminou[N] = {0};
    int trabalho = disponiveis;
    printf("Verificacao: disponiveis inicialmente=%d\n", trabalho);
    int total = 0;
    while (total < N) {
        int escolhido = -1;
        for (int i=0;i<N;i++) {
            if (!terminou[i] && (maximo[i] - aloc[i] <= trabalho)) {
                escolhido = i; break;
            }
        }
        if (escolhido < 0) {
            printf("Nenhum processo restante consegue terminar.\n");
            return 0;
        }
        printf("  P%d termina; devolve %d; disponiveis passam de %d para %d\n",
               escolhido, aloc[escolhido], trabalho, trabalho + aloc[escolhido]);
        trabalho += aloc[escolhido];
        terminou[escolhido] = 1; total++;
    }
    return 1;
}
static int inteiro(const char *s, int a, int b) {
    char *fim; errno=0; long v=strtol(s,&fim,10);
    if (errno|| !*s || *fim || v<a || v>b) {fprintf(stderr,"Numero fora do intervalo %d..%d: %s\n",a,b,s);exit(1);}
    return (int)v;
}
int main(int argc, char **argv) {
    if (argc != 3) {fprintf(stderr,"Uso: %s PROCESSO(0..2) PEDIDO(0..3)\n",argv[0]);return 1;}
    int pid=inteiro(argv[1],0,2);
    int pedido=inteiro(argv[2],0,3);
    int aloc[N];
    for (int i=0;i<N;i++) aloc[i]=alocacao_inicial[i];
    int disp=disponiveis_iniciais;
    printf("Sistema: total de recursos=%d\n", disp + aloc[0]+aloc[1]+aloc[2]);
    for (int i=0;i<N;i++) printf("P%d: alocados=%d maximo=%d falta=%d\n",i,aloc[i],maximo[i],maximo[i]-aloc[i]);
    printf("Pedido: P%d quer +%d recursos; disponiveis=%d\n",pid,pedido,disp);
    if (pedido > disp || pedido > maximo[pid]-aloc[pid]) {
        printf("Pedido INVALIDO ou recursos insuficientes no momento.\n");return 0;
    }
    disp-=pedido; aloc[pid]+=pedido;
    printf("Estado hipotetico APOS concessao: disponiveis=%d\n",disp);
    puts(seguro(aloc,disp) ? "RESULTADO: SEGURO; pedido pode ser concedido." :
                            "RESULTADO: INSEGURO; banqueiro deve adiar o pedido.");
    return 0;
}
