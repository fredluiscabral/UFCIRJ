# P3 — Operação Aurora: laboratório investigativo individual

**Universidade Federal de Ciência e Inovação do Rio de Janeiro (UFCI/RJ)**  
Disciplina: Arquitetura Avançada de Computadores (2026.2).

## Conteúdo

- `Atividade_P3_Investigativa_UFCIRJ.pdf`: roteiro para os estudantes (9 páginas).
- `atividade.tex` e `logo_UFCIRJ.png`: projeto-fonte para Overleaf / pdfLaTeX.
- `codigo/`: oito experimentos executáveis em Ubuntu com GCC e Python 3 + uma extensão opcional MPI.
- `dados/`: CSV históricos do Santos Dumont II, jobs 829508 e 829730 (dados reais fornecidos pela disciplina).
- `modelo/Modelo_Relatorio.md`: estrutura individual para documentar hipóteses, experimentos e reflexões.

## Preparação (Ubuntu)

Requisitos obrigatórios: `gcc`, `make`, `python3`. Não há dependência obrigatória de CUDA, GPU, MPI nem acesso ao SD-II.

```bash
cd P3_Aurora_Laboratorio_Investigativo_Individual/codigo
make
bash executar_basico.sh | tee primeira_execucao.txt
```

O script de demonstração roda exemplos rápidos. A atividade exige **executar novamente** variando os parâmetros propostos no PDF e registrar as próprias evidências.

### Códigos e objetivos

| Arquivo | Experimento | Compilação / execução |
|---|---|---|
| `01_pipeline.py` | Modelo didático de cinco estágios: load-use, forwarding, reordenação e desvio | `python3 01_pipeline.py --help` |
| `02_ilp.c` | Uma cadeia longa versus quatro cadeias aritméticas independentes | `./02_ilp 4000000` |
| `03_localidade.c` | Ordem de acesso row-major: linhas versus colunas | `./03_localidade 2048` |
| `04_false_sharing.c` | Falso compartilhamento de cache, com atomics sem data race | `./04_false_sharing 4 1000000` |
| `05_simd.c` | Autovetorização versus vetorização desativada | `./05_simd_auto 2000000` e `./05_simd_sem 2000000` |
| `06_openmp.c` | Escalabilidade OpenMP em integração numérica | `./06_openmp 20000000 4` |
| `07_mensagens.py` | Particionamento e comunicação entre processos locais | `python3 07_mensagens.py 500000 4` |
| `08_analise_sdii.py` | Leitura e análise de resultados históricos da H100 e de OpenMP | `python3 08_analise_sdii.py` |
| `07_mpi_reducao.c` | **Extensão opcional** real em MPI | `make mpi` e `mpirun -np 4 ./07_mpi_reducao 500000` |

**Observações técnicas importantes:**

- `01_pipeline.py` é **um modelo didático de latência e despacho**, não uma simulação ciclo a ciclo de uma CPU física.
- `02_ilp.c` mantém a quantidade de atualizações aritméticas, mas os valores finais de uma cadeia e quatro cadeias **não têm obrigação de coincidir**.
- `04_false_sharing.c` usa contadores separados por thread e operações atômicas; não há disputa lógica pela mesma variável. O objetivo é investigar possível disputa por linhas de cache, que depende de afinidade e hardware.
- Os dois binários SIMD diferem na flag do compilador `-ftree-vectorize` / `-fno-tree-vectorize`; o código-fonte é o mesmo.
- `07_mensagens.py` usa processos **locais** e filas; não é execução distribuída nem MPI. A extensão MPI é opcional e não vale pontos extras.
- Os tempos dos CSV são históricos do SD-II: OpenMP=5 repetições (mediana), CUDA=1 medição (kernel/transferências), variação de blocos=30 medições (mediana). **Não transforme esses números em medições próprias.**
- O professor avalia qualidade de evidência e explicação, não a rapidez do computador.

## Compilação manual

```bash
cd codigo
make all                  # apenas GCC local
make mpi                  # opcional, se mpicc estiver instalado
make clean                # remove executáveis gerados
```

### Problemas frequentes

- `gcc: command not found`: o Ubuntu precisa de `build-essential` instalado. Use máquina que permita instalar ou ambiente de laboratório.
- `libgomp...` / opção `-fopenmp`: requer GCC com suporte a OpenMP.
- `mpicc not found`: normal; pule o experimento opcional MPI e use o programa de processos locais.
- PC com 2 núcleos: não é obrigatório executar com 4 threads; use os valores disponíveis e justifique.
- Tempos muito próximos de zero: aumente o tamanho do problema ou repita as medições; informe o ajuste no relatório.

## Escopo curricular

A atividade cobre os tópicos iniciais ministrados na disciplina (RISC/CISC, pipeline e hazards), o processamento paralelo relacionado a Flynn, SMP/NUMA e clusters, e os conteúdos posteriores de ILP/superescalar, hierarquia de memória, vetorização, OpenMP, MPI, Amdahl/Gustafson e CUDA. Virtualização/contêineres não foram impostos porque não foi confirmada sua abordagem efetiva em aula.

## Regra de entrega

**Uma pessoa, um relatório PDF, uma entrega individual.** São seis missões, 100 pontos no total, normalizados para nota de 0,0 a 10,0. Cada missão solicita hipóteses, comandos, resultados, interpretação e limites das conclusões.
