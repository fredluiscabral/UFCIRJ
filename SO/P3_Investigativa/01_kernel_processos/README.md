# Missão 1 — O laboratório de clones

**Incidente:** três cópias de um programa dizem possuir "o mesmo" saldo, mas saem com valores diferentes. Em outro teste, os trabalhadores parecem compartilhar uma tabela.

## Rode

```bash
make
./01_processos 3 5
./02_threads 3 5
```

Para observar um programa enquanto está em execução:

```bash
./01_processos 3 8 &
PAI=$!
ps -o pid,ppid,stat,comm -p "$PAI"
ps --ppid "$PAI" -o pid,ppid,stat,comm
wait "$PAI"

./02_threads 3 8 &
PID=$!
ps -L -p "$PID" -o pid,tid,stat,comm
wait "$PID"
```

Opcional, caso `strace` esteja instalado:

```bash
strace -f -e trace=process ./01_processos 2 1
```

*O filtro `trace=process` mostra eventos de controle de processos, não todas as chamadas de sistema. O conteúdo e a ordem da saída podem variar conforme Linux e bibliotecas.*

## Investigação

1. Registre o que muda e o que permanece igual entre PID, PPID e valores exibidos.
2. Execute com um e com quatro trabalhadores. Que propriedades se mantêm?
3. Qual observação permite diferenciar processos de threads? Qual observação **não** basta para isso?
4. Qual é o papel do kernel na criação, observação e encerramento dessas execuções?
5. Crie um teste que coloque em dúvida a afirmação: **"Se dois trabalhadores começam com a mesma variável, toda alteração será vista pelos dois"**.

Relacione os resultados a espaços de endereçamento, modos de execução e chamadas de sistema. Não confunda o número de um PID com a identidade de uma thread.
