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
#define iarg_(dst, src)             (ENC_R(IARG, dst, src, 0))
#define iloc_(n)                    (ENC_R(ILOC, n, 0, 0))
#define icopy_(dst, src)            (ENC_R(ICOPY, dst, src, 0))
#define bra_(offset)                (ENC_J(BRA, offset))
#define bsr_(offset)                (ENC_J(BSR, offset))
#define bz_(dst, offset)            (ENC_I(BZ, dst, offset))
#define bnz_(dst, offset)           (ENC_I(BNZ, dst, offset))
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
#define iaddi_(dst, imm)            (ENC_I(IADDI, dst, imm))

INSTRUCTION *code = (INSTRUCTION[]) {
   iloc_(4),            // 3 local stack slots
   ildi_(0, 1),         // acc = 1
   ildi_(1, 1),         // i = 1
   ildi_(2, 5),         // top = 5
   ige_(3, 1, 2),       // cmp = i >= top
   bnz_(3, 3),          // cmp ? done
   iaddi_(1, 1),        // i = i + 1;
   imul_(0, 1, 0),      // acc = i * acc
   bra_(-5),            // loop
   halt_()              // done
};

int main(int argc, char **argv) {
   VM vm;
   if (vm_init(&vm, 0, argc, argv) != 0) {
      perror("init failed");
      exit(1);
   }
   
   printf("%lld\n", vm_exec(&vm, code));
   return 0;
}
