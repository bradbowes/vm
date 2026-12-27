#include <string.h>
#include <stdlib.h>
#include "vm.h"
#include "asm.h"

#define INITIAL_CAPACITY 256
#define MAX_CAPACITY 1073741824
#define ESCAPE_BUFFER_SIZE 256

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

static ENTRY *create_entry(POOL *p, const char *s, size_t len) {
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

const char *symbol_name(const POOL *p, int sym) {
    if (!p || sym >= p->length || sym < 0) return NULL;
    return p->buffer + sym;
}

void free_pool(POOL *p) {
   if (p != NULL && p->buffer != NULL)
      free((void *)(p->buffer));
}

int intern(PARSE_CONTEXT *ctx, const char *s, size_t len) {
   int h = hash(ctx->hash_size, s, len);
   ENTRY *head = ctx->tbl[h];

   for (ENTRY *e = head; e != NULL; e = e->next) {
      const char *current = symbol_name(ctx->pool, e->offset);
      if (current && strncmp(current, s, len) == 0 && current[len] == '\0')
         return e->offset;
   }

   ENTRY *e1 = create_entry(ctx->pool, s, len);
   if (!e1) return -1;

   e1->next = head;
   ctx->tbl[h] = e1;
   return e1->offset;
}

static unsigned char nibl_value(PARSE_CONTEXT *ctx, unsigned char nibl) {
   if (nibl >= 'a' && nibl <= 'f') return nibl - 'a' + 10;
   if (nibl >= 'A' && nibl <= 'F') return nibl - 'A' + 10;
   if (nibl >= '0' && nibl <= '9') return nibl - '0';

   return 0xFF;
}

// unescape string conforming to regex \"([^\n"\\]|\\([trne'"\\]|x[0-9a-fA-F]{2}))*\"
static int unescape(PARSE_CONTEXT *ctx, const char* s, int len, char *buffer) {

   int in = 0;
   int out = 0;
   while (in < len) {
      if(s[in] == '\\') {
         in++;
         if (in >= len) goto bad_escape;

         switch(s[in++]) {
            case 't':      buffer[out++] = '\t';   break;
            case 'r':      buffer[out++] = '\r';   break;
            case 'n':      buffer[out++] = '\n';   break;
            case 'e':      buffer[out++] = '\x1B'; break;
            case '\'':     buffer[out++] = '\'';   break;
            case '\"':     buffer[out++] = '\"';   break;
            case '\\':     buffer[out++] = '\\';   break;
            case 'x':
               if (in + 1 >= len) goto bad_escape;
               unsigned char nibl_hi = nibl_value(ctx, s[in]);
               unsigned char nibl_lo = nibl_value(ctx, s[in + 1]);
               if (nibl_hi == 0xFF || nibl_lo == 0xFF) goto bad_escape;
               buffer[out++] = (nibl_hi << 4) | nibl_lo;
               in += 2;
               break;
            default:       goto bad_escape;
         }
            
      } else buffer[out++] = s[in++];
   }
   buffer[out] = '\0';
   return out;
   
bad_escape:
   yyerror(ctx, "Bad escape sequence");
   buffer[0] = '\0';
   return 0;
}

int intern_literal(PARSE_CONTEXT *ctx, const char *s, size_t len) {
   static char static_buf[ESCAPE_BUFFER_SIZE] = {'\0'};
   
   int onheap = len > ESCAPE_BUFFER_SIZE - 1;
   char * buffer = onheap ? (char *)malloc(len + 1) : static_buf;
   if (!buffer) return -1;

   int length = unescape(ctx, s, len, buffer);
   int sym = intern(ctx, buffer, length);
   if (onheap) free(buffer);
   return sym;
}
