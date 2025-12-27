CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS = -ldl -Wl,-rpath,.

all: solution

solution: solution.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

solution.o: solution.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f solution solution.o

.PHONY: all clean
