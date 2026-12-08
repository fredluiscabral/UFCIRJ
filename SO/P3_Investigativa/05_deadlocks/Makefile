CC = gcc
CFLAGS = -std=c11 -O0 -Wall -Wextra -Wpedantic
all: 01_duas_chaves 02_banqueiro
01_duas_chaves: 01_duas_chaves.c
	$(CC) $(CFLAGS) -pthread $< -o $@
02_banqueiro: 02_banqueiro.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f 01_duas_chaves 02_banqueiro
.PHONY: all clean
