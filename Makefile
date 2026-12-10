CC ?= gcc
CFLAGS ?= -std=c23 -O2 -Wall -Wextra -Wpedantic

all: qmg2rgba

qmg2rgba: src/qmg2rgba.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f qmg2rgba

.PHONY: all clean
