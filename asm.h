#ifndef ASM_H
#define ASM_H

#define HASH_SIZE 65521

typedef struct {
   char        * buffer;
   size_t      length;
   size_t      capacity;
   size_t      increment;
} POOL;

typedef struct {
   uint32_t    offset;
   struct sym  *next; 
} ENTRY;

typedef struct {
   ENTRY       * tbl;
   POOL        * pool;
} CONTEXT;

int intern(CONTEXT *ctx, const char *s, size_t len);

#endif