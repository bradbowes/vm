%token EOL I_REG F_REG P_REG LABEL ID NUMBER FNUMBER STRING
       OP_0 OP_IMM8 OP_RI OP_RI_RI OP_RI_RI_RI OP_J OP_RI_IMM16
       OP_RF OP_RF_RF OP_RF_RF_RF OP_RF_IMM16 OP_RF_RI
       OP_RI_RF OP_RI_RF_RF OP_RP_RP OP_RP_IMM16 OP_RP_RI
       OP_RI_RP_RI OP_RF_RP_RI OP_RP_RP_RI ICONST FCONST SCONST

%start prog

%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vm.h"

extern int yyparse();
extern FILE* yyin;
extern int yylex();
extern void yyerror(const char*);
%}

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
   | OP_IMM8 NUMBER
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
int main() {
   do {
      yyparse();
   } while(!feof(yyin));

   return 0;
}

