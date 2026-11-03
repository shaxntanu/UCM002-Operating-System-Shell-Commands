CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = cpu_scheduling

.PHONY: all clean

all: $(TARGET)

$(TARGET): cpu_scheduling.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)
