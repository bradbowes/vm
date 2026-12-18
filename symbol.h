#ifndef SYMBOL_H
#define SYMBOL_H

typedef struct sym {
   char        *name;
   struct sym  *next; 
} *SYMBOL;

SYMBOL intern (char *name);

#endif