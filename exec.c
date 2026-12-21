#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "vm.h"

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

   const INSTRUCTION *ip = code;
   INTEGER *ifp = vm->istack;
   REAL *ffp = vm->fstack;
   POINTER *pfp = vm->pstack;

   INTEGER *isp = ifp;
   REAL *fsp = ffp;
   POINTER *psp = pfp;
   FRAME *rsp = vm->rstack;

   POINTER heap_ptr = vm->heap;
   const POINTER top_of_heap = heap_ptr + vm->heap_size;

   while (true) {
      INSTRUCTION i = *ip++;

      switch (OP(i)) {
      case NOP:
         break;
      case HALT:
         return ifp[0];
      case RET:
         isp = ifp;
         fsp = ffp;
         psp = pfp;
         --rsp;
         ip  = rsp->ip;
         ifp = rsp->ifp;
         ffp = rsp->ffp;
         pfp = rsp->pfp;
         break;
      case JMP:
         ip = code + OFF24(i);
         break;
      case CALL:
         *rsp++ = (FRAME){ip, ifp, ffp, pfp};
         ifp = isp;
         ffp = fsp;
         pfp = psp;
         ip = code + OFF24(i);
         break;
      case TAILC:
         isp = ifp;
         fsp = ffp;
         psp = pfp;
         ip = code + OFF24(i);
         break;
      case JIDX: {
         size_t idx = (size_t)IMM16(i) + (size_t)ifp[DST(i)];
         size_t target = (size_t)data->i[idx];
         ip = code + target;
         break;
      }      
      case JZ:
         if (ifp[DST(i)] == 0) ip = code + IMM16(i);
         break;
      case JNZ:
         if (ifp[DST(i)] != 0) ip = code + IMM16(i);
         break;
      case ILOCAL:
         isp = ifp + DST(i) + SRC1(i) + SRC2(i);
         break;
      case IPUSH:
         isp[DST(i)] = ifp[SRC1(i)];
         break;
      case IPOP:
         ifp[DST(i)] = isp[SRC1(i)];
         break;
      case INC: {
         INTEGER result;
         INTEGER delta = IMM16(i);
         if (__builtin_add_overflow(ifp[DST(i)], delta, &result))
            fail("Addition overflow");
         ifp[DST(i)] = result;
         break;
      }
      case DEC: {
         INTEGER result;
         INTEGER delta = IMM16(i);
         if (__builtin_sub_overflow(ifp[DST(i)], delta, &result))
            fail("Subtraction overflow");
         ifp[DST(i)] = result;
         break;
      }
      case ILDI:
         ifp[DST(i)] = IMM16(i);
         break;
      case ILDKI:
         ifp[DST(i)] = data->i[(uint16_t)IMM16(i)];
         break;
      case ILDK:
         ifp[DST(i)] = data->i[ifp[SRC1(i)]];
         break;
      case IMOV:
         ifp[DST(i)] = ifp[SRC1(i)];
         break;
      case IEQ:
         ifp[DST(i)] = ifp[SRC1(i)] == ifp[SRC2(i)];
         break;
      case INEQ:
         ifp[DST(i)] = ifp[SRC1(i)] != ifp[SRC2(i)];
         break;
      case ILT:
         ifp[DST(i)] = ifp[SRC1(i)] < ifp[SRC2(i)];
         break;
      case ILE:
         ifp[DST(i)] = ifp[SRC1(i)] <= ifp[SRC2(i)];
         break;
      case IGT:
         ifp[DST(i)] = ifp[SRC1(i)] > ifp[SRC2(i)];
         break;
      case IGE:
         ifp[DST(i)] = ifp[SRC1(i)] >= ifp[SRC2(i)];
         break;
      case IADD: {
         INTEGER result;
         if (__builtin_add_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
            fail("Addition overflow");
         ifp[DST(i)] = result;
         break;
      }
      case ISUB: {
         INTEGER result;
         if (__builtin_sub_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
            fail("Subtraction overflow");
         ifp[DST(i)] = result;
         break;
      }
      case IMUL: {
         INTEGER result;
         if (__builtin_mul_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result))
            fail("Multiplication overflow");
         ifp[DST(i)] = result;
         break;
      }
      case IDIV: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         check_zero(n);
         if (__builtin_expect (m == INT64_MIN && n == -1, 0))
            fail("Division overflow");
         ifp[DST(i)] = m / n;
         break;
      }
      case IMOD: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         check_zero(n);
         if (__builtin_expect (m == INT64_MIN && n == -1, 0))
            ifp[DST(i)] = 0;
         else
            ifp[DST(i)] = m % n;
         break;
      }
      case INEG: {
         INTEGER result;
         if (__builtin_sub_overflow(0, ifp[SRC1(i)], &result))
            fail("Negation overflow");
         ifp[DST(i)] = result;
         break;
      }
      case IABS: {
         INTEGER n = ifp[SRC1(i)];
         INTEGER result;
         if (__builtin_sub_overflow(0, n, &result))
            fail("ABS overflow");
         ifp[DST(i)] = n < 0 ? result : n;
         break;
      }
      case AND: {
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)];
         ifp[DST(i)] = (INTEGER)(m & n);
         break;
      }
      case OR: {
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)];
         ifp[DST(i)] = (INTEGER)(m | n);
         break;
      }
      case XOR: {
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)];
         ifp[DST(i)] = (INTEGER)(m ^ n);
         break;
      }
      case SHL: {
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)] & 63;
         ifp[DST(i)] = (INTEGER)(m << n);
         break;
      }
      case SHR: {
         /* Logical right shift (zero-fill, implicit unsigned) */
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)] & 63;
         ifp[DST(i)] = (INTEGER)(m >> n);
         break;
      }
      case ASR: {
         /* Arithmetic right shift (sign-extending) */
         WORD m = (WORD)ifp[SRC1(i)];
         WORD n = (WORD)ifp[SRC2(i)] & 63;
         if (n == 0)
            ifp[DST(i)] = (INTEGER)m;
         else
            ifp[DST(i)] = (INTEGER)((m >> n) | (-(m >> 63) << (64 - n)));
         break;
      }
      case NOT:
         ifp[DST(i)] = (INTEGER)(~(WORD)ifp[SRC1(i)]);
         break;
      case FPUSH:
         fsp[DST(i)] = ffp[SRC1(i)];
         break;
      case FLOCAL:
         fsp = ffp + DST(i) + SRC1(i) + SRC2(i);
         break;
      case FPOP:
         ffp[DST(i)] = fsp[SRC1(i)];
         break;
      case FLDKI:
         ffp[DST(i)] = data->f[(uint16_t)IMM16(i)];
         break;
      case FLDK:
         ffp[DST(i)] = data->f[ifp[SRC1(i)]];
         break;
      case FMOV:
         ffp[DST(i)] = ffp[SRC1(i)];
         break;
      case FEQ:
         ifp[DST(i)] = ffp[SRC1(i)] == ffp[SRC2(i)];
         break;
      case FNEQ:
         ifp[DST(i)] = ffp[SRC1(i)] != ffp[SRC2(i)];
         break;
      case FLT:
         ifp[DST(i)] = ffp[SRC1(i)] < ffp[SRC2(i)];
         break;
      case FLE:
         ifp[DST(i)] = ffp[SRC1(i)] <= ffp[SRC2(i)];
         break;
      case FGT:
         ifp[DST(i)] = ffp[SRC1(i)] > ffp[SRC2(i)];
         break;
      case FGE:
         ifp[DST(i)] = ffp[SRC1(i)] >= ffp[SRC2(i)];
         break;
      case FADD:
         ffp[DST(i)] = ffp[SRC1(i)] + ffp[SRC2(i)];
         break;
      case FSUB:
         ffp[DST(i)] = ffp[SRC1(i)] - ffp[SRC2(i)];
         break;
      case FMUL:
         ffp[DST(i)] = ffp[SRC1(i)] * ffp[SRC2(i)];
         break;
      case FDIV: {
         REAL m = ffp[SRC1(i)];
         REAL n = ffp[SRC2(i)];
         if (__builtin_expect (n == 0, 0))
            fail("Divide by zero");
         ffp[DST(i)] = m / n;
         break;
      }
      case FNEG:
         ffp[DST(i)] = -ffp[SRC1(i)];
         break;
      case FABS:
         ffp[DST(i)] = fabs(ffp[SRC1(i)]);
         break;
      case ACOS:
         ffp[DST(i)] = acos(ffp[SRC1(i)]);
         break;
      case ASIN:
         ffp[DST(i)] = asin(ffp[SRC1(i)]);
         break;
      case ATAN:
         ffp[DST(i)] = atan(ffp[SRC1(i)]);
         break;
      case ATAN2:
         ffp[DST(i)] = atan2(ffp[SRC1(i)], ffp[SRC2(i)]);
         break;
      case COS:
         ffp[DST(i)] = cos(ffp[SRC1(i)]);
         break;
      case COSH:
         ffp[DST(i)] = cosh(ffp[SRC1(i)]);
         break;
      case SIN:
         ffp[DST(i)] = sin(ffp[SRC1(i)]);
         break;
      case SINH:
         ffp[DST(i)] = sinh(ffp[SRC1(i)]);
         break;
      case TAN:
         ffp[DST(i)] = tan(ffp[SRC1(i)]);
         break;
      case TANH:
         ffp[DST(i)] = tanh(ffp[SRC1(i)]);
         break;
      case SQRT:
         ffp[DST(i)] = sqrt(ffp[SRC1(i)]);
         break;
      case LOG:
         ffp[DST(i)] = log(ffp[SRC1(i)]);
         break;
      case EXP:
         ffp[DST(i)] = exp(ffp[SRC1(i)]);
         break;
      case POW:
         ffp[DST(i)] = pow(ffp[SRC1(i)], ffp[SRC2(i)]);
         break;
      case FLOOR:
         ffp[DST(i)] = floor(ffp[SRC1(i)]);
         break;
      case CEIL:
         ffp[DST(i)] = ceil(ffp[SRC1(i)]);
         break;
      case TRUNC:
         ffp[DST(i)] = trunc(ffp[SRC1(i)]);
         break;
      case ROUND:
         ffp[DST(i)] = round(ffp[SRC1(i)]);
         break;
      case I2F:
         ffp[DST(i)] = (REAL)ifp[SRC1(i)];
         break;
      case F2I: {
         REAL x = ffp[SRC1(i)];
         if (__builtin_expect(!(x >= -9223372036854775808.0 &&
                                x < 9223372036854775808.0), 0))
            fail("Float to integer overflow");
         ifp[DST(i)] = (INTEGER)x;
         break;
      }
      case PPUSH:
         psp[DST(i)] = pfp[SRC1(i)];
         break;
      case PLOCAL: {
         BYTE r = DST(i);
         BYTE p = SRC1(i);
         BYTE l = SRC2(i);
         psp = pfp + r + p + l;
         if (r > 0) memset(pfp, 0, sizeof(POINTER) * r);
         if (l > 0) memset(pfp + (r + p), 0, sizeof(POINTER) * l);
         break;
      }
      case PPOP:
         pfp[DST(i)] = psp[SRC1(i)];
         break;
      case PLDKI:
         pfp[DST(i)] = (BYTE *)(data->b + (uint16_t)IMM16(i));
         break;
      case PLDK:
         pfp[DST(i)] = (BYTE *)(data->b + ifp[SRC1(i)]);
         break;
      case PMOV:
         pfp[DST(i)] = pfp[SRC1(i)];
         break;
      case PEQ:
         ifp[DST(i)] = pfp[SRC1(i)] == pfp[SRC2(i)];
         break;
      case PNEQ:
         ifp[DST(i)] = pfp[SRC1(i)] != pfp[SRC2(i)];
         break;
      case PNUL:
         ifp[DST(i)] = pfp[SRC1(i)] == 0;
         break;
      case PLD: {
         const INTEGER *base = (const INTEGER *)pfp[SRC1(i)];
         check_null(base);
         INTEGER val;
         memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
         ifp[DST(i)] = val;
         break;
      }
      case PST: {
         INTEGER *base = (INTEGER *)pfp[SRC1(i)];
         check_null(base);
         INTEGER val = ifp[DST(i)];
         memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
         break;
      }
      case FPLD: {
         const REAL *base = (const REAL *)pfp[SRC1(i)];
         check_null(base);
         REAL val;
         memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
         ffp[DST(i)] = val;
         break;
      }
      case FPST: {
         REAL *base = (REAL *)pfp[SRC1(i)];
         check_null(base);
         REAL val = ffp[DST(i)];
         memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
         break;
      }
      case PPLD: {
         const POINTER *base = (const POINTER *)pfp[SRC1(i)];
         check_null(base);
         POINTER val;
         memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
         pfp[DST(i)] = val;
         break;
      }
      case PPST: {
         POINTER *base = (POINTER *)pfp[SRC1(i)];
         check_null(base);
         POINTER val = pfp[DST(i)];
         memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
         break;
      }
      case BPLD: {
         const BYTE *base = (const BYTE *)pfp[SRC1(i)];
         check_null(base);
         BYTE val;
         memcpy(&val, base + ifp[SRC2(i)], sizeof(val));
         ifp[DST(i)] = (INTEGER)val;
         break;
      }
      case BPST: {
         BYTE *base = (BYTE *)pfp[SRC1(i)];
         check_null(base);
         BYTE val = (BYTE)ifp[DST(i)];
         memcpy(base + ifp[SRC2(i)], &val, sizeof(val));
         break;
      }
      case ALLOC: {
         INTEGER raw_sz = ifp[SRC1(i)];
         if (raw_sz < 0)
            fail("Negative allocation size");
         size_t sz = (size_t)raw_sz;
         const BYTE *cur = (const BYTE *)heap_ptr;
         const BYTE *end = (const BYTE *)top_of_heap;
         if (sz > (size_t)(end - cur))
            fail("Out of memory");
         pfp[DST(i)] = heap_ptr;
         heap_ptr = (POINTER)(cur + sz);
         break;
      }
      case ALLOCI: {
         int16_t raw_sz = IMM16(i);
         if (raw_sz < 0)
            fail("Negative allocation size");
         size_t sz = (size_t)raw_sz;
         const BYTE *cur = (const BYTE *)heap_ptr;
         const BYTE *end = (const BYTE *)top_of_heap;
         if (sz > (size_t)(end - cur))
            fail("Out of memory");
         pfp[DST(i)] = heap_ptr;
         heap_ptr = (POINTER)(cur + sz);
         break;
      }
      default:
         fail("Invalid op code\n");
      }
   }
}
