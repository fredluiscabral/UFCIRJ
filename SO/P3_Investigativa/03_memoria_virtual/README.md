# Missão 3 — Os megabytes desaparecidos

**Incidente:** um programa "reservou" memória, mas a medição de RAM parece contradizer o pedido. Outro técnico afirma que mais quadros de página nunca podem piorar um algoritmo de substituição.

## Rode: memória real

```bash
make
./01_memoria 16
./01_memoria 32
./01_memoria 64
```

O programa imprime `VmSize`, `VmRSS` e faltas de página de `/proc`/`getrusage` em três momentos. Os valores incluem overhead do próprio processo; números exatos podem variar. Utilize valores modestos (máximo permitido: **128 MiB**).

## Rode: simulador didático de substituição

```bash
./02_simulador_paginas fifo 3
./02_simulador_paginas fifo 4
./02_simulador_paginas lru 3
./02_simulador_paginas lru 4
```

A sequência padrão pode ser alterada:

```bash
./02_simulador_paginas fifo 3 "1,2,1,3,4,1,2"
```

O simulador não altera os algoritmos de memória virtual do kernel. Ele representa uma política simplificada de substituição com referências conhecidas.

## Investigação

1. Qual é a diferença entre `VmSize` e `VmRSS` observada? Formule uma explicação e teste outra quantidade de memória.
2. Como variam as faltas de página antes e depois de acessar cada página? Uma falta é sempre uma leitura do disco?
3. No simulador, o que muda quando os quadros passam de 3 para 4? Compare políticas. Os resultados confirmam a frase do técnico?
4. Encontre uma nova sequência de referências que produza comportamento diferente do cenário padrão. Explique por que ela é um bom teste.
5. Qual das observações é feita pelo Linux real e qual foi obtida por um **modelo**? Por que essa distinção importa?
