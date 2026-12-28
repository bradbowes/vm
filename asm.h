#ifndef ASM_H
#define ASM_H

#include <stdio.h>
#include "vm.h"

typedef struct {
   char        * buffer;
   size_t      length;
   size_t      capacity;
   size_t      increment;
} POOL;

typedef struct ent {
   int         offset;
   struct ent  * next; 
} ENTRY;

typedef struct sym {
   int         sym;
   int         line;
   int         scope;  // reserved, unused for assembler
   struct sym  *next;
} SYMBOL;

typedef struct {
   ENTRY       ** tbl;
   SYMBOL      ** sym_tab;
   POOL        * pool;
   int         hash_size;
   void        (* error)(void *, const char *);
   int         err_count;
} PARSE_CONTEXT;

BYTE strtobyte(PARSE_CONTEXT *, const char *);

int intern(PARSE_CONTEXT *, const char *, size_t);
int intern_literal(PARSE_CONTEXT *, const char *, size_t);
const char *symbol_name(const POOL *, int);
void free_pool(PARSE_CONTEXT *);
int register_sym(PARSE_CONTEXT *, int, int);
SYMBOL *lookup_sym(PARSE_CONTEXT *, int);


extern int yyparse(PARSE_CONTEXT *ctx);
extern FILE* yyin;
extern void yyerror(PARSE_CONTEXT *ctx, const char*);
extern int yylex(PARSE_CONTEXT *ctx);

#endif