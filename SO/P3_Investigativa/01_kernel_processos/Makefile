CC = gcc
CFLAGS = -std=c11 -O0 -Wall -Wextra -Wpedantic
ALL = 01_processos 02_threads
all: $(ALL)
01_processos: 01_processos.c
	$(CC) $(CFLAGS) $< -o $@
02_threads: 02_threads.c
	$(CC) $(CFLAGS) -pthread $< -o $@
clean:
	rm -f $(ALL)
.PHONY: all clean
