CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic

.PHONY: all clean

all: message_queue

message_queue: message_queue.c
	$(CC) $(CFLAGS) message_queue.c -o message_queue

clean:
	rm -f message_queue
