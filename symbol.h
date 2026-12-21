#ifndef SYMBOL_H
#define SYMBOL_H

typedef struct sym {
   char        *name;
   struct sym  *next; 
} SYMBOL;

uint64_t intern (char *name);

#endif