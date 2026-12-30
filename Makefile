.SUFFIXES:

CC = clang
CFLAGS = -Wall -Wextra -std=gnu17 -fno-math-errno -O3

all: test asm

test: init.o exec.o test.o
	$(CC) -o $@ $^

asm: asm.o asm_lex.o asm_parse.o symbol.o symtab.o
	$(CC) -o $@ $^

init.o: init.c vm.h
	$(CC) -c $< $(CFLAGS)

exec.o: exec.c vm.h
	$(CC) -c $< $(CFLAGS)

symbol.o: symbol.c asm.h
	$(CC) -c $< $(CCFLAGS)
	
symtab.o: symtab.c asm.h
	$(CC) -c $< $(CCFLAGS)

test.o: test.c vm.h
	$(CC) -c $< $(CFLAGS)

asm.o: asm.c asm_parse.tab.h vm.h asm.h
	$(CC) -c $< $(CFLAGS)

asm_lex.o: asm_lex.yy.c asm_parse.tab.h
	$(CC) -c -o $@ $< $(CFLAGS)

asm_parse.o: asm_parse.tab.c
	$(CC) -c -o $@ $< $(CFLAGS)

asm_parse.tab.c asm_parse.tab.h: asm_parse.y vm.h asm.h
	bison -d $<

asm_lex.yy.c: asm_parse.tab.h asm_lex.l vm.h asm.h
	flex -o $@ asm_lex.l

asm_lex.l: lexer_opcode_gen asm_lex.template
	 awk '/---GENERATED-CODE-HERE---/ { system("./lexer_opcode_gen"); next } 1' \
	 asm_lex.template > asm_lex.l
	 
lexer_opcode_gen: lexer_opcode_gen.c opcode.def
	cc -o $@ $< $(CFLAGS)


clean:
	rm -f test asm *.o *.tab.c *.tab.h *.yy.c *.output asm_lex.l \
	lexer_opcode_gen
