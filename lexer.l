%option noyywrap
%{
#include "vm.h"
#include "parser.tab.h"
/* #define YY_DECL int yylex() */

%}

%%

[\t\r ]+             /* ignore whitespace */ ;
;[^\n]*              /* ignore comment */ ;
\n                   { return EOL; }

(?i:r)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval = atoi(yytext + 1);
                                                        return REGISTER; }
                                                        
(?i:r)[0-9]+         { return ERR("bad register format"); }

(?i:halt)            { yylval = HALT; return OP_J0; }
(?i:ret)             { yylval = RET; return OP_J0; }
(?i:arg)             { yylval = ARG; return OP_R2; }
(?i:local)           { yylval = LOCAL; return OP_R1; }
(?i:copy)            { yylval = COPY; return OP_R2; }
(?i:bra)             { yylval = BRA; return OP_J; }
(?i:bsr)             { yylval = BSR; return OP_J; }
(?i:bz)              { yylval = BZ; return OP_RI; }
(?i:bnz)             { yylval = BNZ; return OP_RI; }
(?i:eq)              { yylval = EQ; return OP_R3; }
(?i:neq)             { yylval = NEQ; return OP_R3; }
(?i:lt)              { yylval = LT; return OP_R3; }
(?i:le)              { yylval = LE; return OP_R3; }
(?i:gt)              { yylval = GT; return OP_R3; }
(?i:ge)              { yylval = GE; return OP_R3; }
(?i:ldi)             { yylval = LDI; return OP_RI; }
(?i:add)             { yylval = ADD; return OP_R3; }
(?i:sub)             { yylval = SUB; return OP_R3; }
(?i:mul)             { yylval = MUL; return OP_R3; }
(?i:div)             { yylval = DIV; return OP_R3; }
(?i:mod)             { yylval = MOD; return OP_R3; }
(?i:addi)            { yylval = ADDI; return OP_RI; }
(?i:subi)            { yylval = SUBI; return OP_RI; }

/* istructions omitted */

[-+*/%&|=:,()]       { return yytext[0]; }
[0-9]+               { yylval = atoi(yytext); return NUM; }
[a-z][_a-zA-Z0-9]*   { yylval = intern(yytext); return LABEL; }

%%
