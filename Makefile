CC ?= gcc
CFLAGS ?= -std=c23 -O2 -Wall -Wextra -Wpedantic

all: openqmg

openqmg: src/openqmg.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f openqmg

.PHONY: all clean
