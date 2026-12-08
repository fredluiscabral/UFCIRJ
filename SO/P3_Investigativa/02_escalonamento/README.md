# Missão 2 — A fila invisível

**Incidente:** um serviço consome aproximadamente 2 segundos de CPU, mas um usuário jura que esperou muito mais do que isso.

## Rode

```bash
make
./01_carga_cpu 2

./01_carga_cpu 2 &
./01_carga_cpu 2 &
wait
```

Se `taskset` estiver disponível, identifique um núcleo **permitido** ao seu usuário e repita no mesmo núcleo:

```bash
CPU=$(awk '/Cpus_allowed_list:/ {print $2}' /proc/self/status | cut -d, -f1 | cut -d- -f1)
taskset -c "$CPU" ./01_carga_cpu 2 &
taskset -c "$CPU" ./01_carga_cpu 2 &
wait
```

Para investigar prioridades, teste **no mesmo núcleo**:

```bash
taskset -c "$CPU" ./01_carga_cpu 2 &
nice -n 10 taskset -c "$CPU" ./01_carga_cpu 2 &
wait
```

Se `taskset` não existir, documente a limitação e realize os cenários sem afinidade. `nice` solicita prioridade relativa, mas **não garante** tempos exatos ou ordem de término.

## Investigação

1. Distinga **tempo de CPU** de **tempo de relógio**. O que seus resultados mostram?
2. Que cenário produz uma disputa mais controlada pela CPU? Por quê?
3. Aumentar o número de núcleos disponíveis elimina sempre o problema? Construa um argumento experimental.
4. Interprete o efeito do `nice` sem concluir que números negativos/positivos equivalem diretamente a segundos.
5. Projete um teste adicional que diferencie competição por núcleo de flutuações aleatórias do sistema.

Não use tempos medidos com `strace` para comparar desempenho: a instrumentação pode introduzir sobrecarga.
