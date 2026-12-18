#include <stdio.h>

extern FILE *yyin;
int yylex(void);

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("fopen");
            return 1;
        }
    }

    yylex(); // or yyparse() if using Bison/Yacc

    if (yyin && yyin != stdin) {
        fclose(yyin);
    }
    return 0;
}
