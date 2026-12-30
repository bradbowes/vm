%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vm.h"
#include "asm.h"

extern int yylineno;

int code_ptr = 0;
int data_ptr = 0;

%}

%union {
   OP_CODE  o;
   BYTE     b;
   INTEGER  i;
   WORD     w;
   REAL     r;
   int      s;
   POINTER  p;
}

%param { PARSE_CONTEXT *ctx }

%token      TEXT_TOK DATA_TOK EOL_TOK ICONST_TOK WCONST_TOK FCONST_TOK SCONST_TOK

%token <b>  IREG_TOK FREG_TOK PREG_TOK
            
%token <o>  OP_0 OP_J OP_JR OP_JRC 
            OP_LOCAL OP_PUSHI OP_PUSHF OP_PUSHP OP_POPI OP_POPF OP_POPP
            OP_RI_RI OP_RI_RI_RI 
            OP_RI_IMM16 OP_RI_UIMM16
            OP_RF_RF OP_RF_RF_RF OP_RF_UIMM16 OP_RF_RI
            OP_RI_RF OP_RI_RF_RF OP_RP_RP OP_RP_UIMM16 OP_RP_RI
            OP_RI_RP_RI OP_RF_RP_RI OP_RP_RP_RI OP_RI_RP_RP OP_RI_RP
            
%token <i>  NUM_TOK
%token <r>  FNUM_TOK
%token <s>  LABEL_TOK ID_TOK
%token <p>  STRING_TOK


%start prog


%%

prog:
     doc sections
   ;
   
doc:
     EOL_TOK
   | doc EOL_TOK
   ;
   
sections:
     section
   | sections section
   ;
   
section:
     text_section
   | data_section
   ;
   
text_section:
     TEXT_TOK EOL_TOK text_lines
   ;
   
data_section:
     DATA_TOK EOL_TOK data_lines
   ;
   
text_lines:
     text_line
   | text_lines text_line
   ;
   
data_lines:
     data_line
   | data_lines data_line
   ;
   
text_line:
     LABEL_TOK EOL_TOK                 { register_sym(ctx, $1, code_ptr); }
   | LABEL_TOK instruction EOL_TOK     { register_sym(ctx, $1, code_ptr++); }
   | instruction EOL_TOK               { code_ptr++; }
   | error EOL_TOK                     { yyerrok; }
   | EOL_TOK
   ;

data_line:
     LABEL_TOK EOL_TOK                 { register_sym(ctx, $1, data_ptr); }
   | LABEL_TOK data EOL_TOK            { register_sym(ctx, $1, data_ptr); }
   | data EOL_TOK                      
   | error EOL_TOK                     { yyerrok; }
   | EOL_TOK
   ;

data:
     ICONST_TOK NUM_TOK                { data_ptr += 8; }
   | WCONST_TOK NUM_TOK                { data_ptr += 8; }
   | FCONST_TOK FNUM_TOK               { data_ptr += 8; }
   | SCONST_TOK STRING_TOK             {
         /* 8 bytes gc header, string padded to 8 byte alignment */
         /* TODO: add separate string literal pool with length header
            to account for strings containing \0,
            avoid strlen O(n) calculation during parse */
         data_ptr += (8 + strlen(symbol_name(ctx->pool, $2)) + 7 & ~7); 
      }
   ;
    
instruction:
     OP_0
   | OP_RI_RI IREG_TOK IREG_TOK
   | OP_RI_RI_RI IREG_TOK IREG_TOK IREG_TOK
   | OP_J ID_TOK
   | OP_JR ID_TOK
   | OP_JRC IREG_TOK ID_TOK
   | OP_RI_IMM16 IREG_TOK NUM_TOK
   | OP_RI_UIMM16 IREG_TOK NUM_TOK
   | OP_RF_RF FREG_TOK FREG_TOK
   | OP_RF_RF_RF FREG_TOK FREG_TOK FREG_TOK
   | OP_RF_UIMM16 FREG_TOK NUM_TOK
   | OP_RF_RI FREG_TOK IREG_TOK
   | OP_RI_RF IREG_TOK FREG_TOK
   | OP_RI_RF_RF IREG_TOK FREG_TOK FREG_TOK
   | OP_RP_RP PREG_TOK PREG_TOK
   | OP_RP_UIMM16 PREG_TOK NUM_TOK
   | OP_RP_RI PREG_TOK IREG_TOK
   | OP_RI_RP_RI IREG_TOK PREG_TOK IREG_TOK
   | OP_RF_RP_RI FREG_TOK PREG_TOK IREG_TOK
   | OP_RP_RP_RI PREG_TOK PREG_TOK IREG_TOK
   | OP_RI_RP_RP IREG_TOK PREG_TOK PREG_TOK
   | OP_RI_RP IREG_TOK PREG_TOK
   | OP_LOCAL NUM_TOK NUM_TOK NUM_TOK
   | OP_PUSHI NUM_TOK IREG_TOK
   | OP_POPI IREG_TOK NUM_TOK
   | OP_PUSHF NUM_TOK FREG_TOK
   | OP_POPF FREG_TOK NUM_TOK
   | OP_PUSHP NUM_TOK PREG_TOK
   | OP_POPP PREG_TOK NUM_TOK
   ;

%%

void yyerror(PARSE_CONTEXT *ctx, const char *s) {
   (void)ctx;
   fprintf(stderr, "Line %d: %s\n", yylineno, s);
}

