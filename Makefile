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
	
asm.tab.c asm.tab.h:	asm.y
	bison -d asm.y
	
clean:
	rm -f test *.o asm.tab.c asm.tab.h lex.yy.c
	
