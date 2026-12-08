# Missão 4 — O placar impossível

**Incidente:** o painel de produção deveria contar todas as operações, mas o total oscila. Em outro setor, só duas vagas estão disponíveis, embora seis robôs precisem entrar.

## Rode: o contador

```bash
make
./01_contador sem 1 500000
./01_contador sem 4 500000
./01_contador sem 4 500000
./01_contador sem 4 500000
./01_contador critical 4 500000
./01_contador atomic 4 500000
./01_contador reduction 4 500000
```

O modo `sem` foi propositalmente construído com **acesso concorrente não sincronizado**. Em C/OpenMP, isso é comportamento indefinido, e resultados "corretos" em um teste não validam a implementação. Utilize-o apenas como experimento didático.

## Rode: o hangar

```bash
./02_hangar 1 6
./02_hangar 2 6
./02_hangar 4 6
```

Os programas imprimem a ocupação observada e o tempo decorrido. A ordem das mensagens não é determinística.

## Investigação

1. Qual valor o contador **deveria** mostrar? A comparação entre execução sequencial e paralela ajuda a explicar a diferença?
2. Repetir o modo `sem` sempre produz o mesmo resultado? Por que uma execução isolada não prova a correção de um programa concorrente?
3. Quais mecanismos corrigem o problema? Compare resultado, custo e hipótese sobre o motivo da diferença de desempenho.
4. No hangar, que regra impede a entrada de robôs além da capacidade? Qual papel tem o semáforo e qual papel tem o trecho `critical`?
5. Planeje um teste para separar **exclusão mútua** de **controle de quantidade de acessos simultâneos**.

Lembre-se de que a forma correta de demonstrar um erro de concorrência é analisar as operações e a ordem possível de execução, não apenas observar uma saída errada.
