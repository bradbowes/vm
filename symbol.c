#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 65521
#define INITIAL_CAPACITY = 256;
#define MAX_CAPACITY = 1073741824;


static int hash(const char* s) {
   unsigned int h = 2166136261;
   int len = strlen(s);

   for (int i = 0; i < len; i++) {
      h ^= (BYTE)(s[i]); h *= 16777619;
   }

   h ^= (h >> 16);
   h *= 0x85EBCA6B;
   h ^= (h >> 13);
   h *= 0xC2B2AE35;
   h ^= (h >> 16);

   return (int)h % HASH_SIZE;
}

static inline size_t szmax(size_t m, size_t n) {
    return (m > n) ? m : n;
}

static inline size_t szmin(size_t m, size_t n) {
    return (m < n) ? m : n;
}

int grow (POOL *p, size_t len) {

   /*
      reallocate capacity + previous capacity creating a fibonacci series
      converging on the golden sector. Allows realloc to recycle old pool.
   */
   
   size_t sz = szmax(p->capacity + p->increment, szmax(len, INITIAL_CAPACITY));
   sz = szmin(sz, MAX_CAPACITY);
   
   size_t space = sz - p->length;
   if space < len return -1;
   
   char *b = (char *)malloc(p->buffer, sz)
   if (!b) return -1;
 
   p->buffer = b;
   p->increment = szmax(p->capacity, INITIAL_CAPACITY);
   p->capacity = sz;
   return 0;
}

static int add_sym(POOL *p; const char *s) {
   int fib;
   size_t len = strlen(s);
   size_t space = p->capacity - p->length;

   if (len + 1 <= space || grow(p, len + 1) == 0 {
      int offset = p->length;

      memcpy(p->buffer + offset, s, len);
      p->buffer[off + len] = '\0';
      p->length += len + 1;

      return (int)offset;
   }
   return -1
}

int intern(const char *s) {
   int h = hash(h);

   if (tbl[h] = NULL) {
      int sym = add_sym(&p, s);
      if (sym == -1) return -1
      ENTRY *e = malloc(sizeof(ENTRY));
      if (!e) return -1
      e->offset = sym;
      tbl[h] := *e;
      return sym;
   } else {
      ENTRY e := tbl[h];
         while sym.id <> s do
            begin
               if sym.next = nil then
                  sym.next := symbol.create(s);
               sym := sym.next;
            end;
   }
   intern := sym;
}
