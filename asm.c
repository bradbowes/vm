#include <stdio.h>
#include <stdlib.h>
#include "asm.h"


extern FILE *yyin;
int yyparse(CONTEXT *ctx);

int main(int argc, char **argv) {
   ENTRY tbl[HASH_SIZE];
   POOL pool;

   CONTEXT ctx = {tbl, &pool};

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
   fclose(yyin);
   return status;
}
