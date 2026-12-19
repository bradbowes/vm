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
   jmp_(15),
   ilocal_(1, 1, 3),    // 0 = out, 1 = n, 2 = const(1), 3 = cmp, 4 = tmp1, 5 = tmp2
   ldi_(2, 1),          // const(1)
   gt_(3, 1, 2),        // cmp = (n > 1)
   jnz_(1, 7),          // if (cmp) recurse
   ldi_(0, 1),          // return 1 in r0
   ret_(),
   sub_(4, 1, 2),       // tmp1 = n - 1
   ipush_(1, 1),        // arg0 = n - 1
   call_(1),            // call fact(n - 1)
   ipop_(5, 0),         // tmp2 = result
   mul_(0, 1, 5),       // return = n * tmp2
   ret_(),
   /* main */
   ilocal_(1, 1, 0),    // r0 = arg/result, r1 = temp
   ldi_(1, 5),          // 5!
   ipush_(1, 1),        // arg0 = 5
   call_(1),            // call fact(5)
   ipop_(0, 0),         // r0 = result (120)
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
