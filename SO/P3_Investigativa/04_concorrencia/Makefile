CC = gcc
CFLAGS = -std=c11 -O0 -Wall -Wextra -Wpedantic -fopenmp
all: 01_contador 02_hangar
01_contador: 01_contador.c
	$(CC) $(CFLAGS) $< -o $@
02_hangar: 02_hangar.c
	$(CC) $(CFLAGS) -pthread $< -o $@
clean:
	rm -f 01_contador 02_hangar
.PHONY: all clean
