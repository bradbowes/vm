#ifndef ASM_H
#define ASM_H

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

typedef struct {
   ENTRY       ** tbl;
   POOL        * pool;
   int         hash_size;
} PARSE_CONTEXT;

int intern(PARSE_CONTEXT *ctx, const char *s, size_t len);
const char *symbol_name(const POOL *p, int s);

#endif