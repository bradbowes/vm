.SUFFIXES:

CC = clang
CFLAGS = -Wall -Wextra -std=gnu17 -fno-math-errno -O3

all: test asm

test: init.o exec.o test.o
	$(CC) -o $@ $^

asm: asm.o lex.o parse.o
	$(CC) -o $@ $^

init.o: init.c vm.h
	$(CC) -c $< $(CFLAGS)

exec.o: exec.c vm.h
	$(CC) -c $< $(CFLAGS)

test.o: test.c vm.h
	$(CC) -c $< $(CFLAGS)

asm.o: asm.c grammar.tab.h vm.h asm.h
	$(CC) -c $< $(CFLAGS)

lex.o: lex.yy.c grammar.tab.h
	$(CC) -c -o $@ $< $(CFLAGS)

parse.o: grammar.tab.c
	$(CC) -c -o $@ $< $(CFLAGS)

grammar.tab.c grammar.tab.h: grammar.y vm.h asm.h
	bison -d $<

lex.yy.c: grammar.tab.h tokens.l vm.h asm.h
	flex tokens.l

clean:
	rm -f test asm *.o grammar.tab.c grammar.tab.h lex.yy.c
