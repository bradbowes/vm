#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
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
      printf("%s I%d IA%d\n", "ARG", DST(i), SRC1(i));
      break;
   case LOCAL:
      printf("%s %d\n", "LOCAL", DST(i));
      break;
   case COPY:
      printf("%s IA%d I%d\n", "COPY", DST(i), SRC1(i));
      break;
   case BRA:
      printf("%s %d\n", "BRA", OFF24(i));
      break;
   case BSR:
      printf("%s %d\n", "BSR", OFF24(i));
      break;
   case BZ:
      printf("%s I%d %d\n", "BZ", DST(i), IMM16(i));
      break;
   case BNZ:
      printf("%s I%d %d\n", "BNZ", DST(i), IMM16(i));
      break;
   case INC:
      printf("%s I%d %d\n", "ADDI", DST(i), IMM16(i));
      break;
   case DEC:
      printf("%s I%d %d\n", "DEC", DST(i), IMM16(i));
      break;
   case LDI:
      printf("%s I%d %d\n", "LDI", DST(i), IMM16(i));
      break;
   case LDK:
      printf("%s I%d %d\n", "LDK", DST(i), IMM16(i));
      break;
   case EQ:
      printf("%s I%d I%d I%d\n", "EQ", DST(i), SRC1(i), SRC2(i));
      break;
   case NEQ:
      printf("%s I%d I%d I%d\n", "NEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case LT:
      printf("%s I%d I%d I%d\n", "LT", DST(i), SRC1(i), SRC2(i));
      break;
   case LE:
      printf("%s I%d I%d I%d\n", "LE", DST(i), SRC1(i), SRC2(i));
      break;
   case GT:
      printf("%s I%d I%d I%d\n", "GT", DST(i), SRC1(i), SRC2(i));
      break;
   case GE:
      printf("%s I%d I%d I%d\n", "GE", DST(i), SRC1(i), SRC2(i));
      break;
   case ADD:
      printf("%s I%d I%d I%d\n", "ADD", DST(i), SRC1(i), SRC2(i));
      break;
   case SUB:
      printf("%s I%d I%d I%d\n", "SUB", DST(i), SRC1(i), SRC2(i));
      break;
   case MUL:
      printf("%s I%d I%d I%d\n", "MUL", DST(i), SRC1(i), SRC2(i));
      break;
   case DIV:
      printf("%s I%d I%d I%d\n", "DIV", DST(i), SRC1(i), SRC2(i));
      break;
   case MOD:
      printf("%s I%d I%d I%d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case AND:
      printf("%s I%d I%d I%d\n", "AND", DST(i), SRC1(i), SRC2(i));
      break;
   case OR:
      printf("%s I%d I%d I%d\n", "OR", DST(i), SRC1(i), SRC2(i));
      break;
   case XOR:
      printf("%s I%d I%d I%d\n", "XOR", DST(i), SRC1(i), SRC2(i));
      break;
   case SHL:
      printf("%s I%d I%d I%d\n", "SHL", DST(i), SRC1(i), SRC2(i));
      break;
   case SHR:
      printf("%s I%d I%d I%d\n", "SHR", DST(i), SRC1(i), SRC2(i));
      break;
   case ASR:
      printf("%s I%d I%d I%d\n", "ASR", DST(i), SRC1(i), SRC2(i));
      break;
   case FARG: 
      printf("%s F%d FA%d\n", "FARG", DST(i), SRC1(i));
      break;
   case FLOCAL:
      printf("%s %d\n", "FLOCAL", DST(i));
      break;
   case FCOPY:
      printf("%s FA%d F%d\n", "FCOPY", DST(i), SRC1(i));
      break;
   case FLDK:
      printf("%s F%d %d\n", "FLDK", DST(i), IMM16(i));
      break;
   case FEQ:
      printf("%s I%d F%d F%d\n", "FEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case FNEQ:
      printf("%s I%d F%d F%d\n", "FNEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case FLT:
      printf("%s I%d F%d F%d\n", "FLT", DST(i), SRC1(i), SRC2(i));
      break;
   case FLE:
      printf("%s I%d F%d F%d\n", "FLE", DST(i), SRC1(i), SRC2(i));
      break;
   case FGT:
      printf("%s I%d F%d F%d\n", "FGT", DST(i), SRC1(i), SRC2(i));
      break;
   case FGE:
      printf("%s I%d F%d F%d\n", "FGE", DST(i), SRC1(i), SRC2(i));
      break;
   case FADD:
      printf("%s F%d F%d F%d\n", "FADD", DST(i), SRC1(i), SRC2(i));
      break;
   case FSUB:
      printf("%s F%d F%d F%d\n", "FSUB", DST(i), SRC1(i), SRC2(i));
      break;
   case FMUL:
      printf("%s F%d F%d F%d\n", "FMUL", DST(i), SRC1(i), SRC2(i));
      break;
   case FDIV:
      printf("%s F%d F%d F%d\n", "FDIV", DST(i), SRC1(i), SRC2(i));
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
      
      switch (OP(i)) {
      case HALT:
         return ifp[0];
      case RET:
         if (__builtin_expect (rsp <= vm->rstack, 0)) {
            fprintf(stderr, "Stack underflow\n");
            exit(1);
         } 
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
      case INC: {
         INTEGER result;
         if (__builtin_add_overflow(ifp[DST(i)], IMM16(i), &result)) {
            fprintf(stderr, "Addition overflow\n");
            exit(1);
         }
         ifp[DST(i)] = result;
         break;
      }
      case DEC: {
         INTEGER result;
         if (__builtin_sub_overflow(ifp[DST(i)], IMM16(i), &result)) {
            fprintf(stderr, "Subtraction overflow\n");
            exit(1);
         }
         ifp[DST(i)] = result;
         break;
      }
      case LDI:
         ifp[DST(i)] = IMM16(i);
         break;
      case LDK:
         ifp[DST(i)] = data->i[(uint16_t)IMM16(i)];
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
      case ADD: {
         INTEGER result;
         if (__builtin_add_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result)) {
            fprintf(stderr, "Addition overflow\n");
            exit(1);
         }
         ifp[DST(i)] = result;
         break;
      }
      case SUB: {
         INTEGER result;
         if (__builtin_sub_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result)) {
            fprintf(stderr, "Subtraction overflow\n");
            exit(1);
         }
         ifp[DST(i)] = result;
         break;
      }
      case MUL: {
         INTEGER result;
         if (__builtin_mul_overflow(ifp[SRC1(i)], ifp[SRC2(i)], &result)) {
            fprintf(stderr, "Multiplication overflow\n");
            exit(1);
         }
         ifp[DST(i)] = result;
         break;
      }  
      case DIV: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         if (__builtin_expect (n == 0, 0)) {
            fprintf(stderr, "Divide by zero\n");
            exit(1);
         }
         if (__builtin_expect (m == INT64_MIN && n == -1, 0)) {
            fprintf(stderr, "Division overflow\n");
            exit(1);
         }
         ifp[DST(i)] = m / n;
         break;
      }
      case MOD: {
         INTEGER m = ifp[SRC1(i)];
         INTEGER n = ifp[SRC2(i)];
         if (__builtin_expect (n == 0, 0)) {
            fprintf(stderr, "Divide by zero\n");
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
      case NEG: {
         INTEGER result;
         if (__builtin_sub_overflow(0, ifp[SRC1(i)], &result)) {
            fprintf(stderr, "Negation overflow\n");
            exit(1);
         } else
            ifp[DST(i)] = result;
         break;
      }
      case NOT:
         ifp[DST(i)] = (INTEGER)(~(WORD)ifp[SRC1(i)]);
         break;
      case ABS: {
         INTEGER n = ifp[SRC1(i)];
         INTEGER result;
         if (__builtin_sub_overflow(0, n, &result)) {
            fprintf(stderr, "ABS overflow\n");
            exit(1);
         }
         ifp[DST(i)] = n < 0 ? result : n;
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
         ffp[DST(i)] = data->f[(uint16_t)IMM16(i)];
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
      case FNEG:
         ffp[DST(i)] = ffp[SRC1(i)];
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
                                x < 9223372036854775808.0), 0)) {
            fprintf(stderr, "Float to integer overflow\n");
            exit(1);
         }
         ifp[DST(i)] = (INTEGER)x;
         break;
      }        
      }
   }
}
