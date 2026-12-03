CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic

.PHONY: all clean

all: bankers

bankers: bankers.c
	$(CC) $(CFLAGS) bankers.c -o bankers

clean:
	rm -f bankers
