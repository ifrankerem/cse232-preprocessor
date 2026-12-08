CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCS = main.c table.c parser.c gen_table.c gen_ops.c

pp: $(SRCS) pp.h
	$(CC) $(CFLAGS) -o pp $(SRCS)

clean:
	rm -f pp expanded.c expanded

.PHONY: clean
