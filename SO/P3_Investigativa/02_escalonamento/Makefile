CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
all: 01_carga_cpu
01_carga_cpu: 01_carga_cpu.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f 01_carga_cpu
.PHONY: all clean
