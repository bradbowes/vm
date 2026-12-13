#ifndef VM_H
#define VM_H

#include <stdint.h>
#include <stddef.h>

typedef int64_t            INTEGER;
typedef uint64_t           WORD;
typedef uint32_t           INSTRUCTION;
typedef uint8_t            BYTE;
typedef double             REAL;
typedef void *             POINTER;

#define STACK_SIZE         65536

typedef struct {
   const INSTRUCTION       * ip;
   INTEGER                 * ifp;
   REAL                    * ffp;
   POINTER                 * pfp;
} FRAME;

typedef struct {
   INTEGER                 * i;
   REAL                    * f;
} DATA;

typedef struct {
   INTEGER                 * istack;
   REAL                    * fstack;
   POINTER                 * pstack;
   FRAME                   * rstack;
   int                     argc;
   char                    ** argv;
   size_t                  heap_size;
   BYTE                    * stack_mem;
   size_t                  stack_size;
} VM;

typedef enum {
   HALT,
   RET,
   ARG,
   LOCAL,
   COPY,
   BRA,
   BSR,
   BZ,
   BNZ,
   INC,
   DEC,
   LDI,
   LDK,
   EQ,
   NEQ,
   LT,
   LE,
   GT,
   GE,
   ADD,
   SUB,
   MUL,
   DIV,
   MOD,
   AND,
   OR,
   XOR,
   SHL,
   SHR,
   ASR,
   NEG,
   NOT,
   ABS,
   FARG,
   FLOCAL,
   FCOPY,
   FLDK,
   FEQ,
   FNEQ,
   FLT,
   FLE,
   FGT,
   FGE,
   FADD,
   FSUB,
   FMUL,
   FDIV,
   FNEG,
   FABS,
   ACOS,
   ASIN,
   ATAN,
   ATAN2,
   COS,
   COSH,
   SIN,
   SINH,
   TAN,
   TANH,
   SQRT,
   LOG,
   EXP,
   POW,
   FLOOR,
   CEIL,
   TRUNC,
   ROUND,
   I2F,
   F2I
   
} OP_CODE;

int vm_init(VM *vm, size_t heap_mb, int argc, char **argv);
void vm_free(VM *vm);
INTEGER vm_exec(VM *vm, const INSTRUCTION *code, const DATA *data);

#endif
