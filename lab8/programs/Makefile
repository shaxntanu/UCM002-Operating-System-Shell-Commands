CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic

.PHONY: all clean

all: pipe_demo

pipe_demo: pipe_demo.c
	$(CC) $(CFLAGS) pipe_demo.c -o pipe_demo

clean:
	rm -f pipe_demo
