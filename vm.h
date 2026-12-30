#ifndef VM_H
#define VM_H

#include <stdint.h>
#include "opcode.def"

typedef int64_t            INTEGER;
typedef uint64_t           WORD;
typedef uint32_t           INSTRUCTION;
typedef uint8_t            BYTE;
typedef double             REAL;
typedef BYTE *             POINTER;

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
   POINTER                 heap;
   size_t                  heap_size;
   POINTER                 stack;
   size_t                  stack_size;
} VM;

typedef enum : BYTE {
#define X(name, junk) name##_OP,
OP_CODE_LIST
#undef X
} OP_CODE;


#define OP(i)     ((OP_CODE)((i) & 0xFF))
#define DST(i)    ((BYTE)(((i) >> 8) & 0xFF))
#define SRC1(i)   ((BYTE)(((i) >> 16) & 0xFF))
#define SRC2(i)   ((BYTE)(((i) >> 24) & 0xFF))
#define IMM16(i)  ((int16_t)((i) >> 16))
#define UIMM16(i) ((uint16_t)((i) >> 16))
#define OFF24(i)  (((uint32_t)(i)) >> 8)

int vm_init(VM *vm, size_t heap_mb, int argc, char **argv);
void vm_free(VM *vm);
INTEGER vm_exec(VM *vm, const INSTRUCTION *code, const DATA *data);
void print_ins (INSTRUCTION i);

#endif
