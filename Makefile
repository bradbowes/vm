CC = clang
CFLAGS = -Wall -Wextra -std=gnu17 -fno-math-errno -O3

all:	test

test:	init.o exec.o test.o
	$(CC) -o test init.o exec.o test.o

init.o:	init.c vm.h
	$(CC) -c init.c $(CFLAGS)

exec.o:	exec.c vm.h
	$(CC) -c exec.c $(CFLAGS)

test.o:	test.c vm.h
	$(CC) -c test.c $(CFLAGS)
	
clean:
	rm -f test *.o
