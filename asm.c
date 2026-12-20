#include <stdio.h>
#include <stdlib.h>

extern FILE *yyin;
int yyparse(void);

int main(int argc, char **argv) {
   if (argc < 2) {
      fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
      return 1;
   }

   yyin = fopen(argv[1], "r");
   if (!yyin) {
      perror(argv[1]);
      return 1;
   }

   int status = yyparse();
   fclose(yyin);
   return status;
}
