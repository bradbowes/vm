%{
#include "vm.h"
#include "asm.h"
#include "asm_parse.tab.h"
#define YY_DECL int yylex(PARSE_CONTEXT *ctx)
extern void yyerror(PARSE_CONTEXT *ctx, const char*);

BYTE strtobyte(PARSE_CONTEXT *ctx, const char *s) {
   errno = 0;
   unsigned long val = strtoul(s, NULL, 10);
   if (errno == ERANGE || val > UINT8_MAX)
      yyerror(ctx, "Integer out of range for BYTE");
   return (BYTE)(val & 0xFF);
}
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

(?i:nop)             { yylval.b = NOP;       return OP_0; }
(?i:halt)            { yylval.b = HALT;      return OP_0; }
(?i:ret)             { yylval.b = RET;       return OP_0; }
(?i:jmp)             { yylval.b = JMP;       return OP_J; }
(?i:call)            { yylval.b = CALL;      return OP_J; }
(?i:tailc)           { yylval.b = TAILC;     return OP_J; }
(?i:jidx)            { yylval.b = JIDX;      return OP_RI_UIMM16; }
(?i:bra)             { yylval.b = BRA;       return OP_JR; }
(?i:bz)              { yylval.b = BZ;        return OP_JRC; }
(?i:bnz)             { yylval.b = BNZ;       return OP_JRC; }
(?i:ipush)           { yylval.b = IPUSH;     return OP_PUSHI; }
(?i:ilocal)          { yylval.b = ILOCAL;    return OP_LOCAL; }
(?i:ipop)            { yylval.b = IPOP;      return OP_POPI; }
(?i:inc)             { yylval.b = INC;       return OP_RI_IMM16; }
(?i:dec)             { yylval.b = DEC;       return OP_RI_IMM16; }
(?i:ildi)            { yylval.b = ILDI;      return OP_RI_IMM16; }
(?i:ildki)           { yylval.b = ILDKI;     return OP_RI_UIMM16; }
(?i:ildk)            { yylval.b = ILDK;      return OP_RI_RI; }
(?i:imov)            { yylval.b = IMOV;      return OP_RI_RI; }
(?i:ieq)             { yylval.b = IEQ;       return OP_RI_RI_RI; }
(?i:ineq)            { yylval.b = INEQ;      return OP_RI_RI_RI; }
(?i:ilt)             { yylval.b = ILT;       return OP_RI_RI_RI; }
(?i:ile)             { yylval.b = ILE;       return OP_RI_RI_RI; }
(?i:igt)             { yylval.b = IGT;       return OP_RI_RI_RI; }
(?i:ige)             { yylval.b = IGE;       return OP_RI_RI_RI; }
(?i:iadd)            { yylval.b = IADD;      return OP_RI_RI_RI; }
(?i:isub)            { yylval.b = ISUB;      return OP_RI_RI_RI; }
(?i:imul)            { yylval.b = IMUL;      return OP_RI_RI_RI; }
(?i:idiv)            { yylval.b = IDIV;      return OP_RI_RI_RI; }
(?i:imod)            { yylval.b = IMOD;      return OP_RI_RI_RI; }
(?i:ineg)            { yylval.b = INEG;      return OP_RI_RI; }
(?i:iabs)            { yylval.b = IABS;      return OP_RI_RI; }
(?i:and)             { yylval.b = AND;       return OP_RI_RI_RI; }
(?i:or)              { yylval.b = OR;        return OP_RI_RI_RI; }
(?i:xor)             { yylval.b = XOR;       return OP_RI_RI_RI; }
(?i:shl)             { yylval.b = SHL;       return OP_RI_RI_RI; }
(?i:shr)             { yylval.b = SHR;       return OP_RI_RI_RI; }
(?i:asr)             { yylval.b = ASR;       return OP_RI_RI_RI; }
(?i:not)             { yylval.b = NOT;       return OP_RI_RI; }
(?i:fpush)           { yylval.b = FPUSH;     return OP_PUSHF; }
(?i:flocal)          { yylval.b = FLOCAL;    return OP_LOCAL; }
(?i:fpop)            { yylval.b = FPOP;      return OP_POPF; }
(?i:fldki)           { yylval.b = FLDKI;     return OP_RF_UIMM16; }
(?i:fldk)            { yylval.b = FLDK;      return OP_RF_RI; }
(?i:fmov)            { yylval.b = FMOV;      return OP_RF_RF; }
(?i:feq)             { yylval.b = FEQ;       return OP_RI_RF_RF; }
(?i:fneq)            { yylval.b = FNEQ;      return OP_RI_RF_RF; }
(?i:flt)             { yylval.b = FLT;       return OP_RI_RF_RF; }
(?i:fle)             { yylval.b = FLE;       return OP_RI_RF_RF; }
(?i:fgt)             { yylval.b = FGT;       return OP_RI_RF_RF; }
(?i:fge)             { yylval.b = FGE;       return OP_RI_RF_RF; }
(?i:fadd)            { yylval.b = FADD;      return OP_RF_RF_RF; }
(?i:fsub)            { yylval.b = FSUB;      return OP_RF_RF_RF; }
(?i:fmul)            { yylval.b = FMUL;      return OP_RF_RF_RF; }
(?i:fdiv)            { yylval.b = FDIV;      return OP_RF_RF_RF; }
(?i:fneg)            { yylval.b = FNEG;      return OP_RF_RF; }
(?i:fabs)            { yylval.b = FABS;      return OP_RF_RF; }
(?i:acos)            { yylval.b = ACOS;      return OP_RF_RF; }
(?i:asin)            { yylval.b = ASIN;      return OP_RF_RF; }
(?i:atan)            { yylval.b = ATAN;      return OP_RF_RF; }
(?i:atan2)           { yylval.b = ATAN2;     return OP_RF_RF_RF; }
(?i:cos)             { yylval.b = COS;       return OP_RF_RF; }
(?i:cosh)            { yylval.b = COSH;      return OP_RF_RF; }
(?i:sin)             { yylval.b = SIN;       return OP_RF_RF; }
(?i:sinh)            { yylval.b = SINH;      return OP_RF_RF; }
(?i:tan)             { yylval.b = TAN;       return OP_RF_RF; }
(?i:tanh)            { yylval.b = TANH;      return OP_RF_RF; }
(?i:sqrt)            { yylval.b = SQRT;      return OP_RF_RF; }
(?i:log)             { yylval.b = LOG;       return OP_RF_RF; }
(?i:exp)             { yylval.b = EXP;       return OP_RF_RF; }
(?i:pow)             { yylval.b = POW;       return OP_RF_RF_RF; }
(?i:floor)           { yylval.b = FLOOR;     return OP_RF_RF; }
(?i:ceil)            { yylval.b = CEIL;      return OP_RF_RF; }
(?i:trunc)           { yylval.b = TRUNC;     return OP_RF_RF; }
(?i:round)           { yylval.b = ROUND;     return OP_RF_RF; }
(?i:i2f)             { yylval.b = I2F;       return OP_RF_RI; }
(?i:f2i)             { yylval.b = F2I;       return OP_RI_RF; }
(?i:ppush)           { yylval.b = PPUSH;     return OP_PUSHP; }
(?i:plocal)          { yylval.b = PLOCAL;    return OP_LOCAL; }
(?i:ppop)            { yylval.b = PPOP;      return OP_POPP; }
(?i:pldki)           { yylval.b = PLDKI;     return OP_RP_UIMM16; }
(?i:pldk)            { yylval.b = PLDK;      return OP_RP_RI; }
(?i:pmov)            { yylval.b = PMOV;      return OP_RP_RP; }
(?i:peq)             { yylval.b = PEQ;       return OP_RI_RP_RP; }
(?i:pneq)            { yylval.b = PNEQ;      return OP_RI_RP_RP; }
(?i:pnul)            { yylval.b = PNUL;      return OP_RI_RP; }
(?i:pld)             { yylval.b = PLD;       return OP_RI_RP_RI; }
(?i:pst)             { yylval.b = PST;       return OP_RI_RP_RI; }
(?i:fpld)            { yylval.b = FPLD;      return OP_RF_RP_RI; }
(?i:fpst)            { yylval.b = FPST;      return OP_RF_RP_RI; }
(?i:ppld)            { yylval.b = PPLD;      return OP_RP_RP_RI; }
(?i:ppst)            { yylval.b = PPST;      return OP_RP_RP_RI; }
(?i:bpld)            { yylval.b = BPLD;      return OP_RI_RP_RI; }
(?i:bpst)            { yylval.b = BPST;      return OP_RI_RP_RI; }
(?i:alloc)           { yylval.b = ALLOC;     return OP_RP_RI; }
(?i:alloci)          { yylval.b = ALLOCI;    return OP_RP_UIMM16; }

(?i:iconst)          { return ICONST; }
(?i:fconst)          { return FCONST; }
(?i:sconst)          { return SCONST; }

,                    { return yytext[0]; }

0|[1-9][0-9]*              { yylval.i = strtoll(yytext, NULL, 0); return NUMBER; }
0x[0-9a-fA-F]+             { yylval.i = strtoll(yytext, NULL, 0); return NUMBER; }
(0|[1-9][0-9]*)\.[0-9]+     { yylval.r = strtod(yytext, NULL);  return FNUMBER; }

[_a-zA-Z][_a-zA-Z0-9]*:    { yylval.s = intern(ctx, yytext, yyleng - 1); return LABEL; }
[_a-zA-Z][_a-zA-Z0-9]*     { yylval.s = intern(ctx, yytext, yyleng); return ID; }

.                    { yyerror(ctx, "Bad character"); }
%%
