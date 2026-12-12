#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "vm.h"

#define OP(i)     ((BYTE)((i) & 0xFF))
#define DST(i)    ((BYTE)(((i) >> 8) & 0xFF))
#define SRC1(i)   ((BYTE)(((i) >> 16) & 0xFF))
#define SRC2(i)   ((BYTE)(((i) >> 24) & 0xFF))
#define IMM16(i)  ((int16_t)((i) >> 16))
#define OFF24(i)  (((int32_t)(i)) >> 8)

static void print_ins (INSTRUCTION i) {
   switch (OP(i)) {
   case HALT:
      printf("%s\n", "HALT");
      break;
   case RET:
      printf("%s\n", "RET");
      break;
   case ARG:
      printf("%s %d %d\n", "ARG", DST(i), SRC1(i));
      break;
   case LOCAL:
      printf("%s %d\n", "LOCAL", DST(i));
      break;
   case COPY:
      printf("%s %d %d\n", "COPY", DST(i), SRC1(i));
      break;
   case BRA:
      printf("%s %d\n", "BRA", OFF24(i));
      break;
   case BSR:
      printf("%s %d\n", "BSR", OFF24(i));
      break;
   case BZ:
      printf("%s %d %d\n", "BZ", DST(i), IMM16(i));
      break;
   case BNZ:
      printf("%s %d %d\n", "BNZ", DST(i), IMM16(i));
      break;
   case INC:
      printf("%s %d %d\n", "ADDI", DST(i), IMM16(i));
      break;
   case DEC:
      printf("%s %d %d\n", "DEC", DST(i), IMM16(i));
      break;
   case LDI:
      printf("%s %d %d\n", "LDI", DST(i), IMM16(i));
      break;
   case LDK:
      printf("%s %d %d\n", "LDK", DST(i), IMM16(i));
      break;
   case EQ:
      printf("%s %d %d %d\n", "EQ", DST(i), SRC1(i), SRC2(i));
      break;
   case NEQ:
      printf("%s %d %d %d\n", "NEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case LT:
      printf("%s %d %d %d\n", "LT", DST(i), SRC1(i), SRC2(i));
      break;
   case LE:
      printf("%s %d %d %d\n", "LE", DST(i), SRC1(i), SRC2(i));
      break;
   case GT:
      printf("%s %d %d %d\n", "GT", DST(i), SRC1(i), SRC2(i));
      break;
   case GE:
      printf("%s %d %d %d\n", "GE", DST(i), SRC1(i), SRC2(i));
      break;
   case ADD:
      printf("%s %d %d %d\n", "ADD", DST(i), SRC1(i), SRC2(i));
      break;
   case SUB:
      printf("%s %d %d %d\n", "SUB", DST(i), SRC1(i), SRC2(i));
      break;
   case MUL:
      printf("%s %d %d %d\n", "MUL", DST(i), SRC1(i), SRC2(i));
      break;
   case DIV:
      printf("%s %d %d %d\n", "DIV", DST(i), SRC1(i), SRC2(i));
      break;
   case MOD:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case AND:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case OR:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case XOR:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case SHL:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case SHR:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case ASR:
      printf("%s %d %d %d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   default:
      printf("UNKNOWN (0x%08x)\n", i);
      break;
   }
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
   
   while (true) {
      INSTRUCTION i = *ip++;
      
      /*
      printf("%lld %lld %lld %lld\n", ifp[0], ifp[1], ifp[2], ifp[3]);
      print_ins(i);
      getchar();
      */
      
      switch (OP(i)) {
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
      case ARG:
         isp[DST(i)] = ifp[SRC1(i)];
         break;
      case LOCAL:
         isp = isp + DST(i);
         break;
      case COPY:
         ifp[DST(i)] = isp[SRC1(i)];
         break;
      case BRA:
         ip += OFF24(i);
         break;
      case BSR:
         *rsp++ = (FRAME){ip, ifp, ffp, pfp};
         ifp = isp;
         ffp = fsp;
         pfp = psp;
         ip += OFF24(i);
         break;
      case BZ:
         if (ifp[DST(i)] == 0) ip += IMM16(i);
         break;
      case BNZ:
         if (ifp[DST(i)] != 0) ip += IMM16(i);
         break;
      case INC:
         ifp[DST(i)] += IMM16(i);
         break;
      case DEC:
         ifp[DST(i)] -= IMM16(i);
         break;
      case LDI:
         ifp[DST(i)] = IMM16(i);
         break;
      case LDK:
         ifp[DST(i)] = data->i[IMM16(i)];
         break;
      case EQ:
         ifp[DST(i)] = ifp[SRC1(i)] == ifp[SRC2(i)];
         break;
      case NEQ:
         ifp[DST(i)] = ifp[SRC1(i)] != ifp[SRC2(i)];
         break;
      case LT:
         ifp[DST(i)] = ifp[SRC1(i)] < ifp[SRC2(i)];
         break;
      case LE:
         ifp[DST(i)] = ifp[SRC1(i)] <= ifp[SRC2(i)];
         break;
      case GT:
         ifp[DST(i)] = ifp[SRC1(i)] > ifp[SRC2(i)];
         break;
      case GE:
         ifp[DST(i)] = ifp[SRC1(i)] >= ifp[SRC2(i)];
         break;
      case ADD:
         ifp[DST(i)] = ifp[SRC1(i)] + ifp[SRC2(i)];
         break;
      case SUB:
         ifp[DST(i)] = ifp[SRC1(i)] - ifp[SRC2(i)];
         break;
      case MUL:
         ifp[DST(i)] = ifp[SRC1(i)] * ifp[SRC2(i)];
         break;
      case DIV: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         if (__builtin_expect (n == 0, 0)) {
            fprintf(stderr, "DIVIDE BY ZERO\n");
            exit(1);
         }
         if (__builtin_expect (m == INT64_MIN && n == -1, 0))
            ifp[DST(i)] = INT64_MIN;
         else
            ifp[DST(i)] = m / n;
         break;
      }
      case MOD: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         if (__builtin_expect (n == 0, 0)) {
            fprintf(stderr, "DIVIDE BY ZERO\n");
            exit(1);
         }
         if (__builtin_expect (m == INT64_MIN && n == -1, 0))
            ifp[DST(i)] = 0;
         else
            ifp[DST(i)] = m % n;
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
      case FARG: 
         fsp[DST(i)] = ffp[SRC1(i)];
         break;
      case FLOCAL:
         fsp = fsp + DST(i);
         break;
      case FCOPY:
         ffp[DST(i)] = fsp[SRC1(i)];
         break;
      case FLDK:
         ffp[DST(i)] = data->f[IMM16(i)];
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
         if (__builtin_expect (n == 0, 0)) {
            fprintf(stderr, "DIVIDE BY ZERO\n");
            exit(1);
         }
         ffp[DST(i)] = m / n;
      }
      
      }
   }
}