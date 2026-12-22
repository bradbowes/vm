#include <string.h>
#include <stdlib.h>
#include "vm.h"
#include "asm.h"

#define INITIAL_CAPACITY 256
#define MAX_CAPACITY 1073741824

static int hash(uint32_t hash_size, const char* s, size_t len) {
   unsigned int h = 2166136261;

   for (int i = 0; i < len; i++) {
      h ^= (BYTE)(s[i]); h *= 16777619;
   }

   h ^= (h >> 16);
   h *= 0x85EBCA6B;
   h ^= (h >> 13);
   h *= 0xC2B2AE35;
   h ^= (h >> 16);

   return (int)(h % hash_size);
}

static inline size_t szmax(size_t m, size_t n) {
    return (m > n) ? m : n;
}

static inline size_t szmin(size_t m, size_t n) {
    return (m < n) ? m : n;
}

int grow (POOL *p, size_t len) {

/*
   reallocate current size + previous size, creating a fibonacci series.
   converges on the golden sector. Allows realloc to recycle old pool.
*/
   
   size_t sz = szmax(p->capacity + p->increment, szmax(len, INITIAL_CAPACITY));
   sz = szmin(sz, MAX_CAPACITY);
   size_t space = sz - p->length;
   if (space < len) return -1;
   
   char *b = (char *)realloc(p->buffer, sz);
   if (!b) return -1;
 
   p->buffer = b;
   p->increment = szmax(p->capacity, INITIAL_CAPACITY);
   p->capacity = sz;

   return 0;
}

static int add_sym(POOL *p, const char *s, size_t len) {

   size_t space = p->capacity - p->length;

   if (len < space || grow(p, len + 1) == 0) {
      int offset = p->length;

      memcpy(p->buffer + offset, s, len);
      p->buffer[offset + len] = '\0';
      p->length += len + 1;

      return (int)offset;
   }
   return -1;
}

const char *symbol_name(const POOL *p, int sym) {
    if (!p || sym >= p->length || sym < 0) return NULL;
    return p->buffer + sym;
}

ENTRY *create_entry(POOL *p, const char *s, size_t len) {
   ENTRY *e = (ENTRY *)malloc(sizeof(ENTRY));
   if (!e) return NULL;
   int off = add_sym(p, s, len);
   if (off == -1) {
      free(e);
      return NULL;
   }
   e->offset = off;
   e->next = NULL;
   return e;
}

int intern(PARSE_CONTEXT *ctx, const char *s, size_t len) {
   uint32_t h = hash(ctx->hash_size, s, len);
   ENTRY *head = ctx->tbl[h];

   for (ENTRY *e = head; e != NULL; e = e->next) {
      const char *current = symbol_name(ctx->pool, e->offset);
      if (current && strncmp(current, s, len) == 0 && current[len] == '\0')
         return e->offset;
   }

   ENTRY *e1 = create_entry(ctx->pool, s, len);
   if (!e1) return -1;

   /* Prepend to bucket (O(1), no tail pointer needed) */
   e1->next = head;
   ctx->tbl[h] = e1;
   return e1->offset;
}
