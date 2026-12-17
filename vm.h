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
   BYTE                    * b;
} DATA;

typedef struct {
   INTEGER                 * istack;
   REAL                    * fstack;
   POINTER                 * pstack;
   FRAME                   * rstack;
   int                     argc;
   char                    ** argv;
   BYTE                    * heap;
   size_t                  heap_size;
   BYTE                    * stack;
   size_t                  stack_size;
} VM;

typedef enum : BYTE {
   NOP = 0,
   HALT,
   RET,
   ARG,
   LOCAL,
   COPY,
   BRA,
   BSR,
   JMPI,
   BZ,
   BNZ,
   INC,
   DEC,
   LDI,
   LDKI,
   LDK,
   MOV,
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
   FLDKI,
   FLDK,
   FMOV,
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
   F2I,
   PARG,
   PLOCAL,
   PCOPY,
   PLDKI,
   PLDK,
   PMOV,
   PLD,
   PST,
   FPLD,
   FPST,
   PPLD,
   PPST,
   BPLD,
   BPST,
   ALLOC,
   ALLOCI
} OP_CODE;


#define OP(i)     ((OP_CODE)((i) & 0xFF))
#define DST(i)    ((BYTE)(((i) >> 8) & 0xFF))
#define SRC1(i)   ((BYTE)(((i) >> 16) & 0xFF))
#define SRC2(i)   ((BYTE)(((i) >> 24) & 0xFF))
#define IMM16(i)  ((int16_t)((i) >> 16))
#define OFF24(i)  (((int32_t)(i)) >> 8)

int vm_init(VM *vm, size_t heap_mb, int argc, char **argv);
void vm_free(VM *vm);
INTEGER vm_exec(VM *vm, const INSTRUCTION *code, const DATA *data);
void print_ins (INSTRUCTION i);

#endif
