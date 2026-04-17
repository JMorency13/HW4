# Makefile — Memory Exploration (HW4)
# DO NOT MODIFY THIS FILE.

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -pedantic -g
TARGETS = part_a part_b part_c

.PHONY: all clean

all: $(TARGETS)

part_a: part_a.c
	$(CC) $(CFLAGS) -o $@ $< -lm

part_b: part_b.c
	$(CC) $(CFLAGS) -o $@ $<

part_c: part_c.c
	$(CC) $(CFLAGS) -o $@ $< -lm

clean:
	rm -f $(TARGETS)
