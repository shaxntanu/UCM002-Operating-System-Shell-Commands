CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic

.PHONY: all clean

all: orphan zombie

orphan: orphan.c
	$(CC) $(CFLAGS) orphan.c -o orphan

zombie: zombie.c
	$(CC) $(CFLAGS) zombie.c -o zombie

clean:
	rm -f orphan zombie
