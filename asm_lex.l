%{
#include "vm.h"
#include "asm.h"
#include "asm_parse.tab.h"
#define YY_DECL int yylex(PARSE_CONTEXT *ctx)

%}

%option yylineno
%option nounput noinput
%option noyywrap

%%

[\t\r ]+             /* ignore whitespace */ ;
;[^\n]*              /* ignore comment */ ;
\n                   { return EOL; }

(?i:i)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval.b = strtobyte(ctx, yytext + 1);
                                                        return I_REG; }

(?i:f)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval.b = strtobyte(ctx, yytext + 1);
                                                        return F_REG; }

(?i:p)(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])     { yylval.b = strtobyte(ctx, yytext + 1);
                                                        return P_REG; }

(?i:[ifp])[0-9]+     { yyerror(ctx, "Bad register format"); }

(?i:nop)             { yylval.o = NOP;       return OP_0; }
(?i:halt)            { yylval.o = HALT;      return OP_0; }
(?i:ret)             { yylval.o = RET;       return OP_0; }
(?i:jmp)             { yylval.o = JMP;       return OP_J; }
(?i:call)            { yylval.o = CALL;      return OP_J; }
(?i:tailc)           { yylval.o = TAILC;     return OP_J; }
(?i:jidx)            { yylval.o = JIDX;      return OP_RI_UIMM16; }
(?i:bra)             { yylval.o = BRA;       return OP_JR; }
(?i:bz)              { yylval.o = BZ;        return OP_JRC; }
(?i:bnz)             { yylval.o = BNZ;       return OP_JRC; }
(?i:ipush)           { yylval.o = IPUSH;     return OP_PUSHI; }
(?i:ilocal)          { yylval.o = ILOCAL;    return OP_LOCAL; }
(?i:ipop)            { yylval.o = IPOP;      return OP_POPI; }
(?i:inc)             { yylval.o = INC;       return OP_RI_IMM16; }
(?i:dec)             { yylval.o = DEC;       return OP_RI_IMM16; }
(?i:ildi)            { yylval.o = ILDI;      return OP_RI_IMM16; }
(?i:ildki)           { yylval.o = ILDKI;     return OP_RI_UIMM16; }
(?i:ildk)            { yylval.o = ILDK;      return OP_RI_RI; }
(?i:imov)            { yylval.o = IMOV;      return OP_RI_RI; }
(?i:ieq)             { yylval.o = IEQ;       return OP_RI_RI_RI; }
(?i:ineq)            { yylval.o = INEQ;      return OP_RI_RI_RI; }
(?i:ilt)             { yylval.o = ILT;       return OP_RI_RI_RI; }
(?i:ile)             { yylval.o = ILE;       return OP_RI_RI_RI; }
(?i:igt)             { yylval.o = IGT;       return OP_RI_RI_RI; }
(?i:ige)             { yylval.o = IGE;       return OP_RI_RI_RI; }
(?i:iadd)            { yylval.o = IADD;      return OP_RI_RI_RI; }
(?i:isub)            { yylval.o = ISUB;      return OP_RI_RI_RI; }
(?i:imul)            { yylval.o = IMUL;      return OP_RI_RI_RI; }
(?i:idiv)            { yylval.o = IDIV;      return OP_RI_RI_RI; }
(?i:imod)            { yylval.o = IMOD;      return OP_RI_RI_RI; }
(?i:ineg)            { yylval.o = INEG;      return OP_RI_RI; }
(?i:iabs)            { yylval.o = IABS;      return OP_RI_RI; }
(?i:and)             { yylval.o = AND;       return OP_RI_RI_RI; }
(?i:or)              { yylval.o = OR;        return OP_RI_RI_RI; }
(?i:xor)             { yylval.o = XOR;       return OP_RI_RI_RI; }
(?i:shl)             { yylval.o = SHL;       return OP_RI_RI_RI; }
(?i:shr)             { yylval.o = SHR;       return OP_RI_RI_RI; }
(?i:asr)             { yylval.o = ASR;       return OP_RI_RI_RI; }
(?i:not)             { yylval.o = NOT;       return OP_RI_RI; }
(?i:fpush)           { yylval.o = FPUSH;     return OP_PUSHF; }
(?i:flocal)          { yylval.o = FLOCAL;    return OP_LOCAL; }
(?i:fpop)            { yylval.o = FPOP;      return OP_POPF; }
(?i:fldki)           { yylval.o = FLDKI;     return OP_RF_UIMM16; }
(?i:fldk)            { yylval.o = FLDK;      return OP_RF_RI; }
(?i:fmov)            { yylval.o = FMOV;      return OP_RF_RF; }
(?i:feq)             { yylval.o = FEQ;       return OP_RI_RF_RF; }
(?i:fneq)            { yylval.o = FNEQ;      return OP_RI_RF_RF; }
(?i:flt)             { yylval.o = FLT;       return OP_RI_RF_RF; }
(?i:fle)             { yylval.o = FLE;       return OP_RI_RF_RF; }
(?i:fgt)             { yylval.o = FGT;       return OP_RI_RF_RF; }
(?i:fge)             { yylval.o = FGE;       return OP_RI_RF_RF; }
(?i:fadd)            { yylval.o = FADD;      return OP_RF_RF_RF; }
(?i:fsub)            { yylval.o = FSUB;      return OP_RF_RF_RF; }
(?i:fmul)            { yylval.o = FMUL;      return OP_RF_RF_RF; }
(?i:fdiv)            { yylval.o = FDIV;      return OP_RF_RF_RF; }
(?i:fneg)            { yylval.o = FNEG;      return OP_RF_RF; }
(?i:fabs)            { yylval.o = FABS;      return OP_RF_RF; }
(?i:acos)            { yylval.o = ACOS;      return OP_RF_RF; }
(?i:asin)            { yylval.o = ASIN;      return OP_RF_RF; }
(?i:atan)            { yylval.o = ATAN;      return OP_RF_RF; }
(?i:atan2)           { yylval.o = ATAN2;     return OP_RF_RF_RF; }
(?i:cos)             { yylval.o = COS;       return OP_RF_RF; }
(?i:cosh)            { yylval.o = COSH;      return OP_RF_RF; }
(?i:sin)             { yylval.o = SIN;       return OP_RF_RF; }
(?i:sinh)            { yylval.o = SINH;      return OP_RF_RF; }
(?i:tan)             { yylval.o = TAN;       return OP_RF_RF; }
(?i:tanh)            { yylval.o = TANH;      return OP_RF_RF; }
(?i:sqrt)            { yylval.o = SQRT;      return OP_RF_RF; }
(?i:log)             { yylval.o = LOG;       return OP_RF_RF; }
(?i:exp)             { yylval.o = EXP;       return OP_RF_RF; }
(?i:pow)             { yylval.o = POW;       return OP_RF_RF_RF; }
(?i:floor)           { yylval.o = FLOOR;     return OP_RF_RF; }
(?i:ceil)            { yylval.o = CEIL;      return OP_RF_RF; }
(?i:trunc)           { yylval.o = TRUNC;     return OP_RF_RF; }
(?i:round)           { yylval.o = ROUND;     return OP_RF_RF; }
(?i:i2f)             { yylval.o = I2F;       return OP_RF_RI; }
(?i:f2i)             { yylval.o = F2I;       return OP_RI_RF; }
(?i:ppush)           { yylval.o = PPUSH;     return OP_PUSHP; }
(?i:plocal)          { yylval.o = PLOCAL;    return OP_LOCAL; }
(?i:ppop)            { yylval.o = PPOP;      return OP_POPP; }
(?i:pldki)           { yylval.o = PLDKI;     return OP_RP_UIMM16; }
(?i:pldk)            { yylval.o = PLDK;      return OP_RP_RI; }
(?i:pmov)            { yylval.o = PMOV;      return OP_RP_RP; }
(?i:peq)             { yylval.o = PEQ;       return OP_RI_RP_RP; }
(?i:pneq)            { yylval.o = PNEQ;      return OP_RI_RP_RP; }
(?i:pnul)            { yylval.o = PNUL;      return OP_RI_RP; }
(?i:pld)             { yylval.o = PLD;       return OP_RI_RP_RI; }
(?i:pst)             { yylval.o = PST;       return OP_RI_RP_RI; }
(?i:fpld)            { yylval.o = FPLD;      return OP_RF_RP_RI; }
(?i:fpst)            { yylval.o = FPST;      return OP_RF_RP_RI; }
(?i:ppld)            { yylval.o = PPLD;      return OP_RP_RP_RI; }
(?i:ppst)            { yylval.o = PPST;      return OP_RP_RP_RI; }
(?i:bpld)            { yylval.o = BPLD;      return OP_RI_RP_RI; }
(?i:bpst)            { yylval.o = BPST;      return OP_RI_RP_RI; }
(?i:alloc)           { yylval.o = ALLOC;     return OP_RP_RI; }
(?i:alloci)          { yylval.o = ALLOCI;    return OP_RP_UIMM16; }

(?i:iconst)          { return ICONST; }
(?i:fconst)          { return FCONST; }
(?i:sconst)          { return SCONST; }


-?0|[1-9][0-9]*              { yylval.i = strtoll(yytext, NULL, 0); return NUMBER; }
-?0x[0-9a-fA-F]+             { yylval.i = strtoll(yytext, NULL, 0); return NUMBER; }
-?(0|[1-9][0-9]*)\.[0-9]+    { yylval.r = strtod(yytext, NULL);  return FNUMBER; }

[_a-zA-Z][_a-zA-Z0-9]*:    { yylval.s = intern(ctx, yytext, yyleng - 1); return LABEL; }
[_a-zA-Z][_a-zA-Z0-9]*     { yylval.s = intern(ctx, yytext, yyleng); return ID; }

\"([^"\n\\]|\\[^\n])*\"    { yylval.s = intern_literal(ctx, yytext + 1, yyleng - 2);
                             return STRING; }

.                    { yyerror(ctx, "Bad character"); }

%%
