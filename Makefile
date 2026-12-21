CC = clang
CFLAGS = -Wall -Wextra -std=gnu17 -fno-math-errno -O3


all:	test asm

test:	init.o exec.o test.o
	$(CC) -o test init.o exec.o test.o
	
assem:	assem.o lex.o parse.o

init.o:	init.c vm.h
	$(CC) -c init.c $(CFLAGS)

exec.o:	exec.c vm.h
	$(CC) -c exec.c $(CFLAGS)

test.o:	test.c vm.h
	$(CC) -c test.c $(CFLAGS)
	
asmem.o:	assem.c
	$(CC) -c -o assem.o assem.c $(CFLAGS)

lex.o:	lex.yy.c
	$(CC) -c -o lex.o lex.yy.c $(CFLAGS)

parse.o:	asm.tab.c
	$(CC) -c -o parse.o asm.tab.c $(CFLAGS)

asm.tab.c asm.tab.h:	asm.y vm.h symbol.h
	bison -d asm.y

lex.yy.c:	asm.tab.h asm.l vm.h symbol.h
	flex asm.l

clean:
	rm -f test *.o asm.tab.c asm.tab.h lex.yy.c

