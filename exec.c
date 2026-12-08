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
   case IARG:
      printf("%s %d %d\n", "IARG", DST(i), SRC1(i));
      break;
   case ILOC:
      printf("%s %d\n", "ILOC", DST(i));
      break;
   case ICOPY:
      printf("%s %d %d\n", "ICOPY", DST(i), SRC1(i));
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
   case IEQ:
      printf("%s %d %d %d\n", "IEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case INEQ:
      printf("%s %d %d %d\n", "INEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case ILT:
      printf("%s %d %d %d\n", "ILT", DST(i), SRC1(i), SRC2(i));
      break;
   case ILE:
      printf("%s %d %d %d\n", "ILE", DST(i), SRC1(i), SRC2(i));
      break;
   case IGT:
      printf("%s %d %d %d\n", "IGT", DST(i), SRC1(i), SRC2(i));
      break;
   case IGE:
      printf("%s %d %d %d\n", "IGE", DST(i), SRC1(i), SRC2(i));
      break;
   case ILDI:
      printf("%s %d %d\n", "ILDI", DST(i), IMM16(i));
      break;
   case IADD:
      printf("%s %d %d %d\n", "IADD", DST(i), SRC1(i), SRC2(i));
      break;
   case IADDI:
      printf("%s %d %d\n", "IADDI", DST(i), IMM16(i));
      break;
   case ISUB:
      printf("%s %d %d %d\n", "ISUB", DST(i), SRC1(i), SRC2(i));
      break;
   case IMUL:
      printf("%s %d %d %d\n", "IMUL", DST(i), SRC1(i), SRC2(i));
      break;
   case IDIV:
      printf("%s %d %d %d\n", "IDIV", DST(i), SRC1(i), SRC2(i));
      break;
   }
}

INTEGER vm_exec(VM *vm, const INSTRUCTION *code) {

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
         ip  = rsp->ret_ip;
         ifp = rsp->ifp;
         ffp = rsp->ffp;
         pfp = rsp->pfp;
         break;
      case IARG:
         isp[DST(i)] = ifp[SRC1(i)];
         break;
      case ILOC:
         isp = isp + DST(i);
         break;
      case ICOPY:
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
      case ILDI:
         ifp[DST(i)] = IMM16(i);
         break;  
      case IADD:
         ifp[DST(i)] = ifp[SRC1(i)] + ifp[SRC2(i)];
         break;
      case IADDI:
         ifp[DST(i)] += IMM16(i);
         break;
      case ISUB:
         ifp[DST(i)] = ifp[SRC1(i)] - ifp[SRC2(i)];
         break;
      case IMUL:
         ifp[DST(i)] = ifp[SRC1(i)] * ifp[SRC2(i)];
         break;
      case IDIV: {
         INTEGER m, n;

         m = ifp[SRC1(i)]; n = ifp[SRC2(i)];
         if (__builtin_expect (n == 0, 0)) {
            perror ("DIVIDE BY ZERO");
            exit(1);
         }
         if (__builtin_expect (m == INT64_MIN && n == -1, 0))
            ifp[DST(i)] = INT64_MIN;
         else
            ifp[DST(i)] = m / n;
         break;
      }
      }
   }
}