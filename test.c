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

#define halt_()                     (ENC_J(HALT, 0))
#define ret_()                      (ENC_J(RET, 0))
#define ipush_(dst, src)            (ENC_R(IPUSH, dst, src, 0))
#define ilocal_(a, b, c)            (ENC_R(ILOCAL, a, b, c))
#define ipop_(dst, src)             (ENC_R(IPOP, dst, src, 0))
#define jmp_(offset)                (ENC_J(JMP, offset))
#define call_(offset)               (ENC_J(CALL, offset))
#define jz_(dst, offset)            (ENC_I(JZ, dst, offset))
#define jnz_(dst, offset)           (ENC_I(JNZ, dst, offset))
#define ieq_(dst, src1, src2)       (ENC_R(IEQ, dst, src1, src2))
#define ineq_(dst, src1, src2)      (ENC_R(INEQ, dst, src1, src2))
#define ilt_(dst, src1, src2)       (ENC_R(ILT, dst, src1, src2))
#define ile_(dst, src1, src2)       (ENC_R(ILE, dst, src1, src2))
#define igt_(dst, src1, src2)       (ENC_R(IGT, dst, src1, src2))
#define ige_(dst, src1, src2)       (ENC_R(IGE, dst, src1, src2))
#define ildi_(dst, imm)             (ENC_I(ILDI, dst, imm))
#define iadd_(dst, src1, src2)      (ENC_R(IADD, dst, src1, src2))
#define isub_(dst, src1, src2)      (ENC_R(ISUB, dst, src1, src2))
#define imul_(dst, src1, src2)      (ENC_R(IMUL, dst, src1, src2))
#define idiv_(dst, src1, src2)      (ENC_R(IDIV, dst, src1, src2))
#define inc_(dst, imm)              (ENC_I(INC, dst, imm))
#define dec_(dst, imm)              (ENC_I(DEC, dst, imm))


INSTRUCTION *code = (INSTRUCTION[]) {
/*  0 */   jmp_(13),             // goto main
/*******   fac */
/*  1 */   ilocal_(1, 1, 3),     // 0 = out, 1 = n, 2 = const(1), 3 = cmp, 4 = tmp1, 5 = tmp2
/*  2 */   ildi_(2, 1),          // const(1)
/*  3 */   igt_(3, 1, 2),        // cmp = (n > 1)
/*  4 */   jnz_(1, 7),           // if (cmp) continue
/*  5 */   ildi_(0, 1),          // return 1
/*  6 */   ret_(),
// /*  7 */   dec_(4, 1),           // tmp1 = n - 1
/*  7 */   isub_(4, 1, 2),          // tmp1 = n - 1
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
   if (vm_init(&vm, 0, argc, argv) != 0) {
      fprintf(stderr, "VM initialization failed\n");
      exit(1);
   }
   
   printf("%lld\n", vm_exec(&vm, code, NULL));
   vm_free(&vm);
   return 0;
}
