# P3 Investigativa — O mistério do servidor da UFCI/RJ

**Disciplina:** Sistemas Operacionais · **Docente:** Prof. Frederico Luís Cabral  
**Instituição:** UFCI/RJ — Universidade Federal de Ciência e Inovação do Rio de Janeiro

> **Você foi chamado para investigar um servidor de processamento científico.** Há cinco incidentes aparentemente independentes: processos que parecem ter cópias diferentes dos mesmos dados; trabalhos cuja duração é imprevisível; memória que "aparece" apenas quando usada; resultados paralelos inconsistentes; e serviços que ficam travados. Sua missão não é dar definições: é descobrir evidências e propor explicações.

## Entregas

Leia primeiro **[`atividade.pdf`](atividade.pdf)** (ou o fonte [`atividade.tex`](atividade.tex)). Nele estão os enunciados oficiais, perguntas e critérios. Consulte também [`roteiro_relatorio.md`](roteiro_relatorio.md). Cada missão tem um README próprio com **instruções de reprodução**, não com o gabarito.

A entrega é **individual** e vale **100 pontos** (20 por missão), convertidos para a escala de nota 0 a 10. A nota da P3 pode substituir a menor nota entre P1 e P2, conforme anunciado pelo professor. O prazo e o canal de envio serão comunicados pelo professor. Não inclua dados pessoais sensíveis em capturas de terminal.

| Missão | Área | Arquivos |
|---|---|---|
| 1. O laboratório de clones | Kernel, processos, threads e syscalls | `01_kernel_processos/` |
| 2. A fila invisível | Escalonamento, prioridade e afinidade | `02_escalonamento/` |
| 3. Os megabytes desaparecidos | Memória virtual e substituição de páginas | `03_memoria_virtual/` |
| 4. O placar impossível | Concorrência, OpenMP e semáforos | `04_concorrencia/` |
| 5. O elevador que nunca chega | Deadlocks e algoritmo do banqueiro | `05_deadlocks/` |

## Requisitos

- Linux (Ubuntu 22.04/24.04 ou distribuição equivalente), terminal, GCC e `make`.
- GCC com suporte a OpenMP (`-fopenmp`) e bibliotecas POSIX usuais (`pthread` e `semaphore.h`).
- `ps`, `timeout`, `awk` (básicos no Ubuntu). `taskset` (`util-linux`) para testes opcionais de afinidade; `strace` para observação de syscalls, se disponível.
- Não é necessário acesso root, executar comandos destrutivos, instalar driver ou modificar parâmetros do kernel.

Verifique o ambiente:

```bash
uname -a
gcc --version | head -n 1
make --version | head -n 1
nproc
command -v strace || true
command -v taskset || true
```

Compilação de todos os exemplos, a partir desta pasta:

```bash
make
```

Ou compile por missão: `cd 03_memoria_virtual && make`.

> **Segurança:** na Missão 5 o comando `risco` trava **de propósito**; rode **sempre** com `timeout 3s ...` para encerrar automaticamente. A Missão 3 limita a reserva de memória a 128 MiB. A Missão 4 contém um acesso concorrente sem proteção, *intencional e apenas didático*, cujo comportamento é indefinido.

## O que é uma boa investigação?

Para cada missão, apresente:

1. **Hipótese própria, antes de executar:** o que prevê e por quê.
2. **Protocolo:** comandos, máquina, número de repetições e variável manipulada.
3. **Observações:** pelo menos dois cenários comparáveis, acompanhados de registros reais e sua interpretação.
4. **Explicação:** relacione os resultados aos mecanismos de SO, reconheça dúvidas e limites dos testes.
5. **Teste de refutação:** proponha e execute uma variação que poderia desmentir sua hipótese; não basta "testar de novo".

Resultados diferentes dos exemplos de colegas **não são, por si só, erros**. O importante é permitir que outra pessoa reproduza o teste e compreenda o raciocínio.

## Sobre a autonomia

Você pode consultar livros, páginas oficiais, slides, exemplos e ferramentas digitais, mas o relatório precisa conter **experimentos realmente executados**, observações autorais e explicações que você consiga defender. Não se avalia volume de texto nem conhecimento de sintaxe decorada. Indique as fontes e ajudas usadas.

## Limpeza dos executáveis

```bash
make clean
```

Os fontes `.c`, `Makefile`, PDFs e READMEs são os materiais distribuídos. Executáveis gerados localmente não devem ser enviados ao GitHub.
