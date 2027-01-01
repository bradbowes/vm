#include <stdio.h>
#include <stdlib.h>
#include "vm.h"

#define ENC_R(op, dst, src1, src2) ( \
    ((INSTRUCTION)(BYTE)(op)) | \
    ((INSTRUCTION)(BYTE)(dst)  << 8) | \
    ((INSTRUCTION)(BYTE)(src1) << 16) | \
    ((INSTRUCTION)(BYTE)(src2) << 24) \
)

#define ENC_I(op, dst, imm16) ( \
    ((INSTRUCTION)(BYTE)(op)) | \
    ((INSTRUCTION)(BYTE)(dst) << 8) | \
    (((INSTRUCTION)(uint16_t)(int16_t)(imm16)) << 16) \
)

#define ENC_J(op, off24) ( \
    ((INSTRUCTION)(BYTE)(op)) | \
    ((((INSTRUCTION)(int32_t)(off24)) & 0xFFFFFFU) << 8) \
)

#define halt_()                     (ENC_J(HALT_OP, 0))
#define ret_()                      (ENC_J(RET_OP, 0))
#define ipush_(dst, src)            (ENC_R(IPUSH_OP, dst, src, 0))
#define ilocal_(a, b, c)            (ENC_R(ILOCAL_OP, a, b, c))
#define ipop_(dst, src)             (ENC_R(IPOP_OP, dst, src, 0))
#define jmp_(offset)                (ENC_J(JMP_OP, offset))
#define call_(offset)               (ENC_J(CALL_OP, offset))
#define bz_(dst, offset)            (ENC_I(BZ_OP, dst, offset))
#define bnz_(dst, offset)           (ENC_I(BNZ_OP, dst, offset))
#define ieq_(dst, src1, src2)       (ENC_R(IEQ_OP, dst, src1, src2))
#define ineq_(dst, src1, src2)      (ENC_R(INEQ_OP, dst, src1, src2))
#define ilt_(dst, src1, src2)       (ENC_R(ILT_OP, dst, src1, src2))
#define ile_(dst, src1, src2)       (ENC_R(ILE_OP, dst, src1, src2))
#define igt_(dst, src1, src2)       (ENC_R(IGT_OP, dst, src1, src2))
#define ige_(dst, src1, src2)       (ENC_R(IGE_OP, dst, src1, src2))
#define ildi_(dst, imm)             (ENC_I(ILDI_OP, dst, imm))
#define iadd_(dst, src1, src2)      (ENC_R(IADD_OP, dst, src1, src2))
#define isub_(dst, src1, src2)      (ENC_R(ISUB_OP, dst, src1, src2))
#define imul_(dst, src1, src2)      (ENC_R(IMUL_OP, dst, src1, src2))
#define idiv_(dst, src1, src2)      (ENC_R(IDIV_OP, dst, src1, src2))
#define inc_(dst, imm)              (ENC_I(INC_OP, dst, imm))
#define dec_(dst, imm)              (ENC_I(DEC_OP, dst, imm))


INSTRUCTION *code = (INSTRUCTION[]) {
/*  0 */   jmp_(13),             // goto main
/*******   fac */
/*  1 */   ilocal_(1, 1, 3),     // 0 = out, 1 = n, 2 = const(1), 3 = cmp, 4 = tmp1, 5 = tmp2
/*  2 */   ildi_(2, 1),          // const(1)
/*  3 */   igt_(3, 1, 2),        // cmp = (n > 1)
/*  4 */   bnz_(3, 2),           // if (cmp) continue branch relative to 7
/*  5 */   ildi_(0, 1),          // return 1
/*  6 */   ret_(),
/*  7 */   isub_(4, 1, 2),       // tmp1 = n - 1
/*  8 */   ipush_(1, 4),         // arg0 = tmp1
/*  9 */   call_(1),             // call fact(n - 1)
/* 10 */   ipop_(5, 0),          // tmp2 = result
/* 11 */   imul_(0, 1, 5),       // return = n * tmp2
/* 12 */   ret_(),
/*******   main */
/* 13 */   ilocal_(1, 1, 0),     // 0 = result, 1 = const(5)
/* 14 */   ildi_(1, 5),          // const(5)
/* 15 */   ipush_(1, 1),         // fac arg0 = 5
/* 16 */   call_(1),             // call fac(5)
/* 17 */   ipop_(0, 0),          // return result
/* 18 */   halt_()
};


int main(int argc, char **argv) {
   VM vm;
   if (init_vm(&vm, 0, argc, argv) != 0) {
      fprintf(stderr, "VM initialization failed\n");
      exit(1);
   }
   
   printf("%lld\n", vm_exec(&vm, code, NULL));
   free_vm(&vm);
   return 0;
}
