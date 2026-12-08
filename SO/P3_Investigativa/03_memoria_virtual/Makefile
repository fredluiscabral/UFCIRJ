CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
all: 01_memoria 02_simulador_paginas
01_memoria: 01_memoria.c
	$(CC) $(CFLAGS) $< -o $@
02_simulador_paginas: 02_simulador_paginas.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f 01_memoria 02_simulador_paginas
.PHONY: all clean
