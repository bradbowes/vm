#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "asm.h"

#define HASH_SIZE 65521

extern FILE *yyin;
int yyparse(PARSE_CONTEXT *ctx);

int main(int argc, char **argv) {
   ENTRY *tbl[HASH_SIZE] = {NULL};
   POOL pool = {0};

   PARSE_CONTEXT ctx = {tbl, &pool, HASH_SIZE};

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

   printf("%d\n", intern(&ctx, "dog", 3));
   printf("%d\n", intern(&ctx, "dog", 3));

   lbl = pool.buffer;
   len = strlen(lbl);
   while (len > 0) {
      printf("%s\n", lbl);
      lbl += len + 1;
      len = strlen(lbl);
   }


   fclose(yyin);
   return status;
}
