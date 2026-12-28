#include <stdlib.h>
#include <stdint.h>
#include "asm.h"

static int hash(uint32_t hash_size, int sym) {
   uint32_t u = (uint32_t)sym;
   uint32_t h = 2166136261;

   for (int i = 0; i < 4; i++) {
      h ^= (uint8_t)((u >> (i << 3)) & 0xFF);
      h *= 16777619;
   }

   h ^= (h >> 16);
   h *= 0x85EBCA6B;
   h ^= (h >> 13);
   h *= 0xC2B2AE35;
   h ^= (h >> 16);

   return (int)(h % hash_size);
}

static SYMBOL *create_sym(int sym, int line) {
   SYMBOL *s = (SYMBOL *)malloc(sizeof(SYMBOL));
   if (!s) return NULL;
   s->sym = sym;
   s->line = line;
   s->next = NULL;
   return s;
}

int register_sym(PARSE_CONTEXT *ctx, int sym, int line) {
   int h = hash(ctx->hash_size, sym);
   SYMBOL *head = ctx->sym_tab[h];

   for (SYMBOL *s = head; s != NULL; s = s->next)
      if (sym == s->sym) { ctx->error(ctx, "Duplicate label"); return -1; }

   SYMBOL *s1 = create_sym(sym, line);
   if (!s1) {
      ctx->error(ctx, "Out of memory");
      return -1;
   }
   s1->next = head;
   ctx->sym_tab[h] = s1;
   return 0;
}

SYMBOL *lookup_sym(PARSE_CONTEXT *ctx, int sym) {
   int h = hash(ctx->hash_size, sym);
   SYMBOL *head = ctx->sym_tab[h];

   for (SYMBOL *s = head; s != NULL; s = s->next)
      if (sym == s->sym) return s;
 
   char msg[256];
   const char *name = symbol_name(ctx->pool, sym);
   snprintf(msg, sizeof(msg), "Symbol '%s' is not defined", name ? name : "<unknown>");
   ctx->error(ctx, msg);
   return NULL;
}

