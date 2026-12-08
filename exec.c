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

void vm_exec(VM *vm, const INSTRUCTION *code) {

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
         return;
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
      case BEQ:
         if (ifp[DST(i)] == 0) ip += IMM16(i);
         break;
      case BNE:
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