#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include "vm.h"

#define I_STACK_BYTES     (STACK_SIZE * sizeof(INTEGER))
#define F_STACK_BYTES     (STACK_SIZE * sizeof(REAL))
#define P_STACK_BYTES     (STACK_SIZE * sizeof(POINTER))
#define R_STACK_BYTES     (STACK_SIZE * sizeof(FRAME))

int vm_init(VM *vm, size_t heap_mb, int argc, char **argv) {

   long ps = sysconf(_SC_PAGESIZE);
   if (ps <= 0) return -1;
   size_t page_size = (size_t)ps;

   size_t total_size = I_STACK_BYTES + F_STACK_BYTES + P_STACK_BYTES +
                       R_STACK_BYTES + (page_size * 4);

   memset(vm, 0, sizeof(VM));

   vm->argc = argc;
   vm->argv = argv;

   BYTE *raw = mmap(NULL, total_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON,
                    -1, 0);
   if (raw == MAP_FAILED) return -1;
   vm->stack_mem = raw;
   vm->stack_size = total_size;

   BYTE *cursor = raw;
   
   vm->istack = (INTEGER *)cursor;
   cursor += I_STACK_BYTES;
   if (mprotect(cursor, page_size, PROT_NONE) != 0) goto fail;
   cursor += page_size;

   vm->fstack = (REAL *)cursor;
   cursor += F_STACK_BYTES;
   if (mprotect(cursor, page_size, PROT_NONE) != 0) goto fail;
   cursor += page_size;

   vm->pstack = (POINTER *)cursor;
   cursor += P_STACK_BYTES;
   if (mprotect(cursor, page_size, PROT_NONE) != 0) goto fail;
   cursor += page_size;

   vm->rstack = (FRAME *)cursor;
   cursor += R_STACK_BYTES;
   if (mprotect(cursor, page_size, PROT_NONE) != 0) goto fail;

   vm->heap_size = heap_mb * 1024 * 1024;

   return 0;
   
fail:
   munmap(raw, total_size);
   memset(vm, 0, sizeof(VM));
   return -1;
}

void vm_free (VM *vm) {
   if (!vm || !vm->stack_mem) return;
   munmap(vm->stack_mem, vm->stack_size);
   memset(vm, 0, sizeof(VM));
}

