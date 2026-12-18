%option noyywrap
%{
#include "vm.h"
#include "asm.tab.h"
/* #define YY_DECL int yylex() */

%}

%%

[\t\r ]+             /* ignore whitespace */ ;
;[^\n]*              /* ignore comment */ ;
\n                   { return EOL; }

(?i:i)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval = atoi(yytext + 1);
                                                        return I_REG; }

(?i:f)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval = atoi(yytext + 1);
                                                        return F_REG; }

(?i:p)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval = atoi(yytext + 1);
                                                        return P_REG; }

(?i:[ifp])[0-9]+     { return ERR("bad register format"); }

(?i:nop)             { yylval = NOP;    return OP_0; }
(?i:halt)            { yylval = HALT;   return OP_0; }
(?i:ret)             { yylval = RET;    return OP_0; }
(?i:arg)             { yylval = ARG;    return OP_RI_RI; }
(?i:local)           { yylval = LOCAL;  return OP_IMM8; }
(?i:copy)            { yylval = COPY;   return OP_RI_RI; }
(?i:bra)             { yylval = BRA;    return OP_J; }
(?i:bsr)             { yylval = BSR;    return OP_J; }
(?i:jmpi)            { yylval = JMPI;   return OP_RI_IMM16; }
(?i:bz)              { yylval = BZ;     return OP_RI_IMM16; }
(?i:bnz)             { yylval = BNZ;    return OP_RI_IMM16; }
(?i:inc)             { yylval = INC;    return OP_RI_IMM16; }
(?i:dec)             { yylval = DEC;    return OP_RI_IMM16; }
(?i:ldi)             { yylval = LDI;    return OP_RI_IMM16; }
(?i:ldki)            { yylval = LDKI;   return OP_RI_IMM16; }
(?i:ldk)             { yylval = LDK;    return OP_RI_RI; }
(?i:mov)             { yylval = MOV;    return OP_RI_RI; }
(?i:eq)              { yylval = EQ;     return OP_RI_RI_RI; }
(?i:neq)             { yylval = NEQ;    return OP_RI_RI_RI; }
(?i:lt)              { yylval = LT;     return OP_RI_RI_RI; }
(?i:le)              { yylval = LE;     return OP_RI_RI_RI; }
(?i:gt)              { yylval = GT;     return OP_RI_RI_RI; }
(?i:ge)              { yylval = GE;     return OP_RI_RI_RI; }
(?i:add)             { yylval = ADD;    return OP_RI_RI_RI; }
(?i:sub)             { yylval = SUB;    return OP_RI_RI_RI; }
(?i:mul)             { yylval = MUL;    return OP_RI_RI_RI; }
(?i:div)             { yylval = DIV;    return OP_RI_RI_RI; }
(?i:mod)             { yylval = MOD;    return OP_RI_RI_RI; }
(?i:and)             { yylval = AND;    return OP_RI_RI_RI; }
(?i:or)              { yylval = OR;     return OP_RI_RI_RI; }
(?i:xor)             { yylval = XOR;    return OP_RI_RI_RI; }
(?i:shl)             { yylval = SHL;    return OP_RI_RI_RI; }
(?i:shr)             { yylval = SHR;    return OP_RI_RI_RI; }
(?i:asr)             { yylval = ASR;    return OP_RI_RI_RI; }
(?i:neg)             { yylval = NEG;    return OP_RI_RI; }
(?i:not)             { yylval = NOT;    return OP_RI_RI; }
(?i:abs)             { yylval = ABS;    return OP_RI_RI; }
(?i:farg)            { yylval = FARG;   return OP_RF_RF; }
(?i:flocal)          { yylval = FLOCAL; return OP_IMM8; }
(?i:fcopy)           { yylval = FCOPY;  return OP_RF_RF; }
(?i:fldki)           { yylval = FLDKI;  return OP_RF_IMM16; }
(?i:fldk)            { yylval = FLDK;   return OP_RF_RI; }
(?i:fmov)            { yylval = FMOV;   return OP_RF_RF; }
(?i:feq)             { yylval = FEQ;    return OP_RI_RF_RF; }
(?i:fneq)            { yylval = FNEQ;   return OP_RI_RF_RF; }
(?i:flt)             { yylval = FLT;    return OP_RI_RF_RF; }
(?i:fle)             { yylval = FLE;    return OP_RI_RF_RF; }
(?i:fgt)             { yylval = FGT;    return OP_RI_RF_RF; }
(?i:fge)             { yylval = FGE;    return OP_RI_RF_RF; }
(?i:fadd)            { yylval = FADD;   return OP_RF_RF_RF; }
(?i:fsub)            { yylval = FSUB;   return OP_RF_RF_RF; }
(?i:fmul)            { yylval = FMUL;   return OP_RF_RF_RF; }
(?i:fdiv)            { yylval = FDIV;   return OP_RF_RF_RF; }
(?i:fneg)            { yylval = FNEG;   return OP_RF_RF; }
(?i:fabs)            { yylval = FABS;   return OP_RF_RF; }
(?i:acos)            { yylval = ACOS;   return OP_RF_RF; }
(?i:asin)            { yylval = ASIN;   return OP_RF_RF; }
(?i:atan)            { yylval = ATAN;   return OP_RF_RF; }
(?i:atan2)           { yylval = ATAN2;  return OP_RF_RF_RF; }
(?i:cos)             { yylval = COS;    return OP_RF_RF; }
(?i:cosh)            { yylval = COSH;   return OP_RF_RF; }
(?i:sin)             { yylval = SIN;    return OP_RF_RF; }
(?i:sinh)            { yylval = SINH;   return OP_RF_RF; }
(?i:tan)             { yylval = TAN;    return OP_RF_RF; }
(?i:tanh)            { yylval = TANH;   return OP_RF_RF; }
(?i:sqrt)            { yylval = SQRT;   return OP_RF_RF; }
(?i:log)             { yylval = LOG;    return OP_RF_RF; }
(?i:exp)             { yylval = EXP;    return OP_RF_RF; }
(?i:pow)             { yylval = POW;    return OP_RF_RF_RF; }
(?i:floor)           { yylval = FLOOR;  return OP_RF_RF; }
(?i:ceil)            { yylval = CEIL;   return OP_RF_RF; }
(?i:trunc)           { yylval = TRUNC;  return OP_RF_RF; }
(?i:round)           { yylval = ROUND;  return OP_RF_RF; }
(?i:i2f)             { yylval = I2F;    return OP_RF_RI; }
(?i:f2i)             { yylval = F2I;    return OP_RI_RF; }
(?i:parg)            { yylval = PARG;   return OP_RP_RP; }
(?i:plocal)          { yylval = PLOCAL; return OP_IMM8; }
(?i:pcopy)           { yylval = PCOPY;  return OP_RP_RP; }
(?i:pldki)           { yylval = PLDKI;  return OP_RP_IMM16; }
(?i:pldk)            { yylval = PLDK;   return OP_RP_RI; }
(?i:pmov)            { yylval = PMOV;   return OP_RP_RP; }
(?i:pld)             { yylval = PLD;    return OP_RI_RP_RI; }
(?i:pst)             { yylval = PST;    return OP_RI_RP_RI; }
(?i:fpld)            { yylval = FPLD;   return OP_RF_RP_RI; }
(?i:fpst)            { yylval = FPST;   return OP_RF_RP_RI; }
(?i:ppld)            { yylval = PPLD;   return OP_RP_RP_RI; }
(?i:ppst)            { yylval = PPST;   return OP_RP_RP_RI; }
(?i:bpld)            { yylval = BPLD;   return OP_RI_RP_RI; }
(?i:bpst)            { yylval = BPST;   return OP_RI_RP_RI; }
(?i:alloc)           { yylval = ALLOC;  return OP_RP_RI; }
(?i:alloci)          { yylval = ALLOCI; return OP_RP_IMM16; }

(?i:iconst)          { return ICONST; }
(?i:fconst)          { return FCONST; }
(?i:sconst)          { return SCONST; }

[-+*/()=]                  { return yytext[0]; }
0|[1-9][0-9]*              { yylval = atoi(yytext); return NUMBER; }
0|[1-9][0-9]*.[0-9]+       { return FNUMBER; }
\"([^\"\\\n]|\\(['"?\\abfnrtv]|[0-7]{1,3}|x[0-9a-fA-F]+))*\"   { return STRING; }
[_a-zA-Z][_a-zA-Z0-9]*:    { yylval = intern(yytext); return LABEL; }
[_a-zA-Z][_a-zA-Z0-9]*     { yylval = intern(yytext); return ID; }


%%
