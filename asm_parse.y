%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vm.h"
#include "asm.h"

extern int yylineno;
extern int yyparse(PARSE_CONTEXT *ctx);
extern FILE* yyin;
extern void yyerror(PARSE_CONTEXT *ctx, const char*);
extern int yylex(PARSE_CONTEXT *ctx);
%}

%union {
   BYTE     b;
   INTEGER  i;
   WORD     w;
   REAL     r;
   int      s;
   POINTER  p;
}

%param { PARSE_CONTEXT *ctx }

%token      EOL ICONST FCONST SCONST

%token <b>  I_REG F_REG P_REG
            OP_0 OP_RI OP_RI_RI OP_RI_RI_RI OP_J
            OP_LOCAL OP_PUSHI OP_PUSHF OP_PUSHP OP_POPI OP_POPF OP_POPP
            OP_RI_IMM16
            OP_RF OP_RF_RF OP_RF_RF_RF OP_RF_IMM16 OP_RF_RI
            OP_RI_RF OP_RI_RF_RF OP_RP_RP OP_RP_IMM16 OP_RP_RI
            OP_RI_RP_RI OP_RF_RP_RI OP_RP_RP_RI OP_RI_RP_RP OP_RI_RP
            
%token <i>  NUMBER
%token <r>  FNUMBER
%token <s>  LABEL ID
%token <p>  STRING

%start prog


%%

prog:
     lines
   ;
   
lines:
     line
   | lines line
   ;
   
line:
     def EOL
   | LABEL EOL
   | LABEL instruction EOL
   | instruction EOL
   | LABEL data EOL
   | data EOL
   | EOL
   ;

def:
     ID '=' expr
   | ID '=' FNUMBER
   | ID '=' STRING
   ;

data:
     ICONST expr
   | FCONST FNUMBER
   | SCONST STRING
   ;
    
instruction:
     OP_0
   | OP_RI I_REG
   | OP_RI_RI I_REG I_REG
   | OP_RI_RI_RI I_REG I_REG I_REG
   | OP_J ID
   | OP_RI_IMM16 I_REG expr
   | OP_RF F_REG
   | OP_RF_RF F_REG F_REG
   | OP_RF_RF_RF F_REG F_REG F_REG
   | OP_RF_IMM16 F_REG expr
   | OP_RF_RI F_REG I_REG
   | OP_RI_RF I_REG F_REG
   | OP_RI_RF_RF I_REG F_REG F_REG
   | OP_RP_RP P_REG P_REG
   | OP_RP_IMM16 P_REG expr
   | OP_RP_RI P_REG I_REG
   | OP_RI_RP_RI I_REG P_REG I_REG
   | OP_RF_RP_RI F_REG P_REG I_REG
   | OP_RP_RP_RI P_REG P_REG I_REG
   | OP_RI_RP_RP I_REG P_REG P_REG
   | OP_RI_RP I_REG P_REG
   | OP_LOCAL NUMBER NUMBER NUMBER
   | OP_PUSHI NUMBER I_REG
   | OP_POPI I_REG NUMBER
   | OP_PUSHF NUMBER F_REG
   | OP_POPF F_REG NUMBER
   | OP_PUSHP NUMBER P_REG
   | OP_POPP P_REG NUMBER
   ;

expr:
     expr '+' product
   | expr '-' product
   | product
   ;

product:
     product '*' factor
   | product '/' factor
   | factor
   ;

factor:
     ID
   | NUMBER
   | '-' factor
   | '(' expr ')'
   ;

%%

void yyerror(PARSE_CONTEXT *ctx, const char *s) {
   (void)ctx;
   fprintf(stderr, "Line %d: %s\n", yylineno, s);
}

