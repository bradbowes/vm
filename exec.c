#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "vm.h"
#include "opcode.def"

static inline void fail(const char *msg) {
   fprintf(stderr, "%s\n", msg);
   exit(1);
}

static inline void check_null(const void* p) {
   if (__builtin_expect(p == NULL, 0))
      fail ("NULL pointer dereference");
}

static inline void check_zero(INTEGER n) {
   if (__builtin_expect (n == 0, 0))
      fail("Divide by zero");
}

INTEGER vm_exec(VM *vm, const INSTRUCTION *code, const DATA *data) {

   static const void *jmp_tbl[] = {
   #define X(name, _) &&L_##name,
   OP_CODE_LIST
   #undef X
   };

   const INSTRUCTION    * restrict ip = code;
   INTEGER              * restrict ifp = vm->istack;
   REAL                 * restrict ffp = vm->fstack;
   POINTER              * restrict pfp = vm->pstack;

   INTEGER              * restrict isp = ifp;
   REAL                 * restrict fsp = ffp;
   POINTER              * restrict psp = pfp;
   FRAME                * restrict rsp = vm->rstack;

   POINTER heap_ptr = vm->heap;
   const POINTER top_of_heap = heap_ptr + vm->heap_size;

   INSTRUCTION i;
   #define NEXT { i = *ip++; goto *jmp_tbl[OP(i)]; }
   
   NEXT;

   L_NOP:
      NEXT;
   L_HALT:
      return ifp[0];
   L_RET:
      isp = ifp;
      fsp = ffp;
      psp = pfp;
      --rsp;
      ip  = rsp->ip;
      ifp = rsp->ifp;
      ffp = rsp->ffp;
      pfp = rsp->pfp;
      NEXT;
   L_JMP:
      ip = code + OFF24(i);
      NEXT;
   L_CALL:
      *rsp++ = (FRAME){ip, ifp, ffp, pfp};
      ifp = isp;
      ffp = fsp;
      pfp = psp;
      ip = code + OFF24(i);
      NEXT;
   L_TAILC:
      isp = ifp;
      fsp = ffp;
      psp = pfp;
      ip = code + OFF24(i);
      NEXT;
   L_JIDX: {
      size_t idx =  (size_t)ifp[DST(i)] + (size_t)IMM16(i);
      size_t target = (size_t)data->i[idx];
      ip = code + target;
      NEXT;
   }      
   L_BRA:
      ip += IMM16(i);
      NEXT;
   L_BZ:
      if (ifp[DST(i)] == 0) ip += IMM16(i);
      NEXT;
   L_BNZ:
      if (ifp[DST(i)] != 0) ip += IMM16(i);
      NEXT;
   L_ILOCAL:
      isp = ifp + DST(i) + SRC1(i) + SRC2(i);
      NEXT;
   L_IPUSH:
      isp[DST(i)] = ifp[SRC1(i)];
      NEXT;
   L_IPOP:
      ifp[DST(i)] = isp[SRC1(i)];
      NEXT;
   L_INC: {
      INTEGER result;
      INTEGER delta = IMM16(i);
      if (__builtin_add_overflow(ifp[DST(i)], delta, &result))
         fail("Addition overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_DEC: {
      INTEGER result;
      INTEGER delta = IMM16(i);
      if (__builtin_sub_overflow(ifp[DST(i)], delta, &result))
         fail("Subtraction overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_ILDI:
      ifp[DST(i)] = IMM16(i);
      NEXT;
   L_ILDKI:
      ifp[DST(i)] = data->i[UIMM16(i)];
      NEXT;
   L_ILDK:
      ifp[DST(i)] = data->i[(size_t)(ifp[SRC1(i)])];
      NEXT;
   L_IMOV:
      ifp[DST(i)] = ifp[SRC1(i)];
      NEXT;
   L_IEQ:
      ifp[DST(i)] = ifp[SRC1(i)] == ifp[SRC2(i)];
      NEXT;
   L_INEQ:
      ifp[DST(i)] = ifp[SRC1(i)] != ifp[SRC2(i)];
      NEXT;
   L_ILT:
      ifp[DST(i)] = ifp[SRC1(i)] < ifp[SRC2(i)];
      NEXT;
   L_ILE:
      ifp[DST(i)] = ifp[SRC1(i)] <= ifp[SRC2(i)];
      NEXT;
   L_IGT:
      ifp[DST(i)] = ifp[SRC1(i)] > ifp[SRC2(i)];
      NEXT;
   L_IGE:
      ifp[DST(i)] = ifp[SRC1(i)] >= ifp[SRC2(i)];
      NEXT;
   L_IADD: {
      INTEGER result;
      if (__builtin_add_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
         fail("Addition overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_ISUB: {
      INTEGER result;
      if (__builtin_sub_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
         fail("Subtraction overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_IMUL: {
      INTEGER result;
      if (__builtin_mul_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
         fail("Multiplication overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_IDIV: {
      INTEGER m = ifp[SRC1(i)];
      INTEGER n = ifp[SRC2(i)];
      check_zero(n);
      if (__builtin_expect (m == INT64_MIN && n == -1, 0))
         fail("Division overflow");
      ifp[DST(i)] = m / n;
      NEXT;
   }
   L_IMOD: {
      INTEGER m = ifp[SRC1(i)];
      INTEGER n = ifp[SRC2(i)];
      check_zero(n);
      if (__builtin_expect (m == INT64_MIN && n == -1, 0))
         ifp[DST(i)] = 0;
      else
         ifp[DST(i)] = m % n;
      NEXT;
   }
   L_INEG: {
      INTEGER result;
      if (__builtin_sub_overflow(0, ifp[SRC1(i)], &result))
         fail("Negation overflow");
      ifp[DST(i)] = result;
      NEXT;
   }
   L_IABS: {
      INTEGER n = ifp[SRC1(i)];
      INTEGER result;
      if (__builtin_sub_overflow(0, n, &result))
         fail("ABS overflow");
      ifp[DST(i)] = n < 0 ? result : n;
      NEXT;
   }
   L_AND: {
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)];
      ifp[DST(i)] = (INTEGER)(m & n);
      NEXT;
   }
   L_OR: {
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)];
      ifp[DST(i)] = (INTEGER)(m | n);
      NEXT;
   }
   L_XOR: {
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)];
      ifp[DST(i)] = (INTEGER)(m ^ n);
      NEXT;
   }
   L_SHL: {
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)] & 63;
      ifp[DST(i)] = (INTEGER)(m << n);
      NEXT;
   }
   L_SHR: {
      /* Logical right shift (zero-fill, implicit unsigned) */
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)] & 63;
      ifp[DST(i)] = (INTEGER)(m >> n);
      NEXT;
   }
   L_ASR: {
      /* Arithmetic right shift (sign-extending) */
      WORD m = (WORD)ifp[SRC1(i)];
      WORD n = (WORD)ifp[SRC2(i)] & 63;
      if (n == 0)
         ifp[DST(i)] = (INTEGER)m;
      else
         ifp[DST(i)] = (INTEGER)((m >> n) | (-(m >> 63) << (64 - n)));
      NEXT;
   }
   L_NOT:
      ifp[DST(i)] = (INTEGER)(~(WORD)ifp[SRC1(i)]);
      NEXT;
   L_FPUSH:
      fsp[DST(i)] = ffp[SRC1(i)];
      NEXT;
   L_FLOCAL:
      fsp = ffp + DST(i) + SRC1(i) + SRC2(i);
      NEXT;
   L_FPOP:
      ffp[DST(i)] = fsp[SRC1(i)];
      NEXT;
   L_FLDKI:
      ffp[DST(i)] = data->f[UIMM16(i)];
      NEXT;
   L_FLDK:
      ffp[DST(i)] = data->f[(size_t)(ifp[(SRC1(i))])];
      NEXT;
   L_FMOV:
      ffp[DST(i)] = ffp[SRC1(i)];
      NEXT;
   L_FEQ:
      ifp[DST(i)] = ffp[SRC1(i)] == ffp[SRC2(i)];
      NEXT;
   L_FNEQ:
      ifp[DST(i)] = ffp[SRC1(i)] != ffp[SRC2(i)];
      NEXT;
   L_FLT:
      ifp[DST(i)] = ffp[SRC1(i)] < ffp[SRC2(i)];
      NEXT;
   L_FLE:
      ifp[DST(i)] = ffp[SRC1(i)] <= ffp[SRC2(i)];
      NEXT;
   L_FGT:
      ifp[DST(i)] = ffp[SRC1(i)] > ffp[SRC2(i)];
      NEXT;
   L_FGE:
      ifp[DST(i)] = ffp[SRC1(i)] >= ffp[SRC2(i)];
      NEXT;
   L_FADD:
      ffp[DST(i)] = ffp[SRC1(i)] + ffp[SRC2(i)];
      NEXT;
   L_FSUB:
      ffp[DST(i)] = ffp[SRC1(i)] - ffp[SRC2(i)];
      NEXT;
   L_FMUL:
      ffp[DST(i)] = ffp[SRC1(i)] * ffp[SRC2(i)];
      NEXT;
   L_FDIV: {
      REAL m = ffp[SRC1(i)];
      REAL n = ffp[SRC2(i)];
      if (__builtin_expect (n == 0, 0))
         fail("Divide by zero");
      ffp[DST(i)] = m / n;
      NEXT;
   }
   L_FNEG:
      ffp[DST(i)] = -ffp[SRC1(i)];
      NEXT;
   L_FABS:
      ffp[DST(i)] = fabs(ffp[SRC1(i)]);
      NEXT;
   L_ACOS:
      ffp[DST(i)] = acos(ffp[SRC1(i)]);
      NEXT;
   L_ASIN:
      ffp[DST(i)] = asin(ffp[SRC1(i)]);
      NEXT;
   L_ATAN:
      ffp[DST(i)] = atan(ffp[SRC1(i)]);
      NEXT;
   L_ATAN2:
      ffp[DST(i)] = atan2(ffp[SRC1(i)], ffp[SRC2(i)]);
      NEXT;
   L_COS:
      ffp[DST(i)] = cos(ffp[SRC1(i)]);
      NEXT;
   L_COSH:
      ffp[DST(i)] = cosh(ffp[SRC1(i)]);
      NEXT;
   L_SIN:
      ffp[DST(i)] = sin(ffp[SRC1(i)]);
      NEXT;
   L_SINH:
      ffp[DST(i)] = sinh(ffp[SRC1(i)]);
      NEXT;
   L_TAN:
      ffp[DST(i)] = tan(ffp[SRC1(i)]);
      NEXT;
   L_TANH:
      ffp[DST(i)] = tanh(ffp[SRC1(i)]);
      NEXT;
   L_SQRT:
      ffp[DST(i)] = sqrt(ffp[SRC1(i)]);
      NEXT;
   L_LOG:
      ffp[DST(i)] = log(ffp[SRC1(i)]);
      NEXT;
   L_EXP:
      ffp[DST(i)] = exp(ffp[SRC1(i)]);
      NEXT;
   L_POW:
      ffp[DST(i)] = pow(ffp[SRC1(i)], ffp[SRC2(i)]);
      NEXT;
   L_FLOOR:
      ffp[DST(i)] = floor(ffp[SRC1(i)]);
      NEXT;
   L_CEIL:
      ffp[DST(i)] = ceil(ffp[SRC1(i)]);
      NEXT;
   L_TRUNC:
      ffp[DST(i)] = trunc(ffp[SRC1(i)]);
      NEXT;
   L_ROUND:
      ffp[DST(i)] = round(ffp[SRC1(i)]);
      NEXT;
   L_I2F:
      ffp[DST(i)] = (REAL)ifp[SRC1(i)];
      NEXT;
   L_F2I: {
      REAL x = ffp[SRC1(i)];
      if (__builtin_expect(!(x >= -9223372036854775808.0 &&
                             x < 9223372036854775808.0), 0))
         fail("Float to integer overflow");
      ifp[DST(i)] = (INTEGER)x;
      NEXT;
   }
   L_PPUSH:
      psp[DST(i)] = pfp[SRC1(i)];
      NEXT;
   L_PLOCAL: {
      BYTE r = DST(i);
      BYTE p = SRC1(i);
      BYTE l = SRC2(i);
      psp = pfp + r + p + l;
      if (r > 0) memset(pfp, 0, sizeof(POINTER) * r);
      if (l > 0) memset(pfp + (r + p), 0, sizeof(POINTER) * l);
      NEXT;
   }
   L_PPOP:
      pfp[DST(i)] = psp[SRC1(i)];
      NEXT;
   L_PLDKI:
      pfp[DST(i)] = (BYTE *)(data->b + UIMM16(i));
      NEXT;
   L_PLDK:
      pfp[DST(i)] = (POINTER)(data->b + (size_t)(ifp[(SRC1(i))]));
      NEXT;
   L_PMOV:
      pfp[DST(i)] = pfp[SRC1(i)];
      NEXT;
   L_PEQ:
      ifp[DST(i)] = pfp[SRC1(i)] == pfp[SRC2(i)];
      NEXT;
   L_PNEQ:
      ifp[DST(i)] = pfp[SRC1(i)] != pfp[SRC2(i)];
      NEXT;
   L_PNUL:
      ifp[DST(i)] = pfp[SRC1(i)] == 0;
      NEXT;
   L_IPLD: {
      const INTEGER *base = (const INTEGER *)pfp[SRC1(i)];
      check_null(base);
      INTEGER val;
      memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
      ifp[DST(i)] = val;
      NEXT;
   }
   L_IPST: {
      INTEGER *base = (INTEGER *)pfp[SRC1(i)];
      check_null(base);
      INTEGER val = ifp[DST(i)];
      memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
      NEXT;
   }
   L_FPLD: {
      const REAL *base = (const REAL *)pfp[SRC1(i)];
      check_null(base);
      REAL val;
      memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
      ffp[DST(i)] = val;
      NEXT;
   }
   L_FPST: {
      REAL *base = (REAL *)pfp[SRC1(i)];
      check_null(base);
      REAL val = ffp[DST(i)];
      memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
      NEXT;
   }
   L_PPLD: {
      const POINTER *base = (const POINTER *)pfp[SRC1(i)];
      check_null(base);
      POINTER val;
      memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
      pfp[DST(i)] = val;
      NEXT;
   }
   L_PPST: {
      POINTER *base = (POINTER *)pfp[SRC1(i)];
      check_null(base);
      POINTER val = pfp[DST(i)];
      memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
      NEXT;
   }
   L_BPLD: {
      const BYTE *base = (const BYTE *)pfp[SRC1(i)];
      check_null(base);
      BYTE val;
      memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
      ifp[DST(i)] = (INTEGER)val;
      NEXT;
   }
   L_BPST: {
      BYTE *base = (BYTE *)pfp[SRC1(i)];
      check_null(base);
      BYTE val = (BYTE)ifp[DST(i)];
      memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
      NEXT;
   }
   L_ALLOC: {
      size_t sz = (WORD)(ifp[SRC1(i)]);
      if (sz > (size_t)(top_of_heap - heap_ptr))
         fail("Out of memory");
      pfp[DST(i)] = heap_ptr;
      heap_ptr += sz;
      NEXT;
   }
   L_ALLOCI: {
      size_t sz = UIMM16(i);
      if (sz > (size_t)(top_of_heap - heap_ptr))
         fail("Out of memory");
      pfp[DST(i)] = heap_ptr;
      heap_ptr += sz;
      NEXT;
   }
   L_SYS: {
      fail("SYS Not implememted yet.");
      NEXT;
   }
}
