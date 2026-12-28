#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "asm.h"

#define HASH_SIZE 4093



BYTE strtobyte(PARSE_CONTEXT *ctx, const char *s) {
   errno = 0;
   unsigned long val = strtoul(s, NULL, 10);
   if (errno == ERANGE || val > UINT8_MAX)
      yyerror(ctx, "Integer out of range for BYTE");
   return (BYTE)(val & 0xFF);
}

void err(void *userdata, const char *msg) {
   PARSE_CONTEXT *ctx = userdata;
   if (ctx) ctx->err_count++;
   yyerror(ctx, msg);
}

int main(int argc, char **argv) {
   ENTRY *tbl[HASH_SIZE] = {NULL};
   SYMBOL *symtab[HASH_SIZE] = {NULL};
   POOL pool = {0};

   PARSE_CONTEXT ctx = { tbl, symtab, &pool, HASH_SIZE, err, 0 };

   if (argc < 2) {
      fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
      return 1;
   }

   yyin = fopen(argv[1], "r");
   if (!yyin) {
      perror(argv[1]);
      return 1;
   }

   int status = yyparse(&ctx);

   char *lbl = pool.buffer;
   size_t len = strlen(lbl);
   while (len > 0) {
      printf("%s\n", lbl);
      lbl += len + 1;
      len = strlen(lbl);
   }

   fclose(yyin);
   return status;
}
