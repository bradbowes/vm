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
#define arg_(dst, src)              (ENC_R(ARG, dst, src, 0))
#define local_(n)                   (ENC_R(LOCAL, n, 0, 0))
#define copy_(dst, src)             (ENC_R(COPY, dst, src, 0))
#define bra_(offset)                (ENC_J(BRA, offset))
#define bsr_(offset)                (ENC_J(BSR, offset))
#define bz_(dst, offset)            (ENC_I(BZ, dst, offset))
#define bnz_(dst, offset)           (ENC_I(BNZ, dst, offset))
#define eq_(dst, src1, src2)        (ENC_R(EQ, dst, src1, src2))
#define neq_(dst, src1, src2)       (ENC_R(NEQ, dst, src1, src2))
#define lt_(dst, src1, src2)        (ENC_R(LT, dst, src1, src2))
#define le_(dst, src1, src2)        (ENC_R(LE, dst, src1, src2))
#define gt_(dst, src1, src2)        (ENC_R(GT, dst, src1, src2))
#define ge_(dst, src1, src2)        (ENC_R(GE, dst, src1, src2))
#define ldi_(dst, imm)              (ENC_I(LDI, dst, imm))
#define add_(dst, src1, src2)       (ENC_R(ADD, dst, src1, src2))
#define sub_(dst, src1, src2)       (ENC_R(SUB, dst, src1, src2))
#define mul_(dst, src1, src2)       (ENC_R(MUL, dst, src1, src2))
#define div_(dst, src1, src2)       (ENC_R(DIV, dst, src1, src2))
#define inc_(dst, imm)              (ENC_I(INC, dst, imm))


INSTRUCTION *code = (INSTRUCTION[]) {
   bra_(14),
   local_(3),           // reserve r0 (n), r1 (cmp / n-1), r2 (rec result)
   ldi_(1, 1),
   gt_(1, 0, 1),        // r1 = (n > 1)
   bnz_(1, 2),          // if (n > 1) recurse
   ldi_(0, 1),          // return 1 in r0
   ret_(),
   copy_(1, 0),         // wait: r1 = r0 (or use iaddi on a copy: r1 = n - 1)
   ldi_(1, 1),
   sub_(1, 0, 1),       // r1 = n - 1
   arg_(0, 1),          // pass arg0 = n - 1 to callee's r0
   bsr_(-11),           // call fact(n - 1)
   copy_(2, 0),         // r2 = callee's return value (isp[0])
   mul_(0, 0, 2),       // r0 = n * fact(n - 1)
   ret_(),
   local_(2),           // r0 = arg/result, r1 = temp
   ldi_(1, 5),          // 5!
   arg_(0, 1),          // arg0 = 5
   bsr_(-18),           // call fact(5)
   copy_(0, 0),         // r0 = result (120)
   halt_()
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
