CFLAGS = -fPIC -Wall -Wextra
LDFLAGS = -shared

all: libsolution.so

libsolution.so: solution.o
	$(CC) $(LDFLAGS) -o $@ $^

solution.o: solution.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *.so
