# P3 — Dossiê individual da Operação Aurora

**Nome:**  
**Turma:**  
**Data:**  
**Sistema operacional e versão:**  
**Modelo da CPU e núcleos lógicos:**  
**GCC / Python:**  

## Registro de metodologia

Explique como executou os testes, se repetiu os experimentos, quais programas em segundo plano poderiam interferir e se ajustou parâmetros por limitações do seu computador.

---

## Missão 1 — Pipeline

**Hipótese antes da execução:**  

**Comandos executados:**  

| Cenário | Bolhas | Ciclos estimados | Diferença |
|---|---:|---:|---:|
| Forwarding, original | | | |
| Forwarding, reordenada | | | |
| Sem forwarding | | | |
| Desvio tomado | | | |

**Análise das dependências e resultado:**  

**O que o simulador não permite concluir:**  

## Missão 2 — ILP

**Hipótese:**  

| Passos | Uma cadeia (s) | Quatro cadeias (s) | Razão |
|---:|---:|---:|---:|
| 4.000.000 | | | |
| 12.000.000 | | | |

**Dependências, ILP, renomeação e ROB:**  

**Limites das conclusões:**  

## Missão 3 — Memória/cache

**Hipótese sobre os acessos:**  

| N | Linhas (s) | Colunas (s) | Razão |
|---:|---:|---:|---:|
| 1024 | | | |
| 4096 | | | |

**Hipótese sobre false sharing:**  

| Threads | Contíguos (s) | Separados (s) | Razão |
|---:|---:|---:|---:|
| 1 | | | |
| 2 | | | |
| 4 (se disponível) | | | |

**Interpretação usando caches, SMP e NUMA:**  

**Limitações:**  

## Missão 4 — SIMD

**Hipótese:**  

| N | Vetorização automática (s) | Vetorização desligada (s) | Razão |
|---:|---:|---:|---:|
| 2.000.000 | | | |
| 8.000.000 | | | |

**Relatório do compilador (trecho relevante):**  

**Vetorização e dependências:**  

**Por que 256 bits não garantem 8x:**  

## Missão 5 — OpenMP e CUDA

**Hipótese:**  

| Threads | Tempo (s) | Speedup relativo a 1 thread |
|---:|---:|---:|
| 1 | | 1,00 |
| 2 | | |
| 4 (se disponível) | | |

**Cálculo de Amdahl (10% sequencial; 4 processadores):**  

**O que mudaria com aumento de problema (Gustafson):**  

**Análise do CSV SD-II (OpenMP × CUDA; tamanhos 256 e 1024):**  

**Comparação dos blocos 16x16 e 32x8:**  

**Limitações do experimento original (5 vs 1 vs 30 medições):**  

## Missão 6 — Processos, mensagens e MPI

**Hipótese:**  

| Processos | Tempo (s) | Total da redução | Correto? |
|---:|---:|---:|---|
| 1 | | | |
| 2 | | | |
| 4 | | | |

**Partição dos dados e o custo da comunicação:**  

**Diagrama ou descrição da proposta MPI entre quatro computadores:**  

**Parecer final (8–12 linhas; três cenários, duas evidências próprias e uma ressalva):**  

---

## Referências e ferramentas consultadas

Indique apenas fontes e ferramentas realmente utilizadas. Diferencie resultados medidos na sua máquina dos dados fornecidos pelo professor.
