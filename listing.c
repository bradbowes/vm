#include <stdio.h>
#include "vm.h"

void print_ins (INSTRUCTION i) {
   switch (OP(i)) {
   case HALT:
      printf("%s\n", "HALT");
      break;
   case RET:
      printf("%s\n", "RET");
      break;
   case ARG:
      printf("%s I%d IA%d\n", "ARG", DST(i), SRC1(i));
      break;
   case LOCAL:
      printf("%s %d\n", "LOCAL", DST(i));
      break;
   case COPY:
      printf("%s IA%d I%d\n", "COPY", DST(i), SRC1(i));
      break;
   case BRA:
      printf("%s %d\n", "BRA", OFF24(i));
      break;
   case BSR:
      printf("%s %d\n", "BSR", OFF24(i));
      break;
   case BZ:
      printf("%s I%d %d\n", "BZ", DST(i), IMM16(i));
      break;
   case BNZ:
      printf("%s I%d %d\n", "BNZ", DST(i), IMM16(i));
      break;
   case INC:
      printf("%s I%d %d\n", "INC", DST(i), IMM16(i));
      break;
   case DEC:
      printf("%s I%d %d\n", "DEC", DST(i), IMM16(i));
      break;
   case LDI:
      printf("%s I%d %d\n", "LDI", DST(i), IMM16(i));
      break;
   case LDK:
      printf("%s I%d %d\n", "LDK", DST(i), IMM16(i));
      break;
   case EQ:
      printf("%s I%d I%d I%d\n", "EQ", DST(i), SRC1(i), SRC2(i));
      break;
   case NEQ:
      printf("%s I%d I%d I%d\n", "NEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case LT:
      printf("%s I%d I%d I%d\n", "LT", DST(i), SRC1(i), SRC2(i));
      break;
   case LE:
      printf("%s I%d I%d I%d\n", "LE", DST(i), SRC1(i), SRC2(i));
      break;
   case GT:
      printf("%s I%d I%d I%d\n", "GT", DST(i), SRC1(i), SRC2(i));
      break;
   case GE:
      printf("%s I%d I%d I%d\n", "GE", DST(i), SRC1(i), SRC2(i));
      break;
   case ADD:
      printf("%s I%d I%d I%d\n", "ADD", DST(i), SRC1(i), SRC2(i));
      break;
   case SUB:
      printf("%s I%d I%d I%d\n", "SUB", DST(i), SRC1(i), SRC2(i));
      break;
   case MUL:
      printf("%s I%d I%d I%d\n", "MUL", DST(i), SRC1(i), SRC2(i));
      break;
   case DIV:
      printf("%s I%d I%d I%d\n", "DIV", DST(i), SRC1(i), SRC2(i));
      break;
   case MOD:
      printf("%s I%d I%d I%d\n", "MOD", DST(i), SRC1(i), SRC2(i));
      break;
   case AND:
      printf("%s I%d I%d I%d\n", "AND", DST(i), SRC1(i), SRC2(i));
      break;
   case OR:
      printf("%s I%d I%d I%d\n", "OR", DST(i), SRC1(i), SRC2(i));
      break;
   case XOR:
      printf("%s I%d I%d I%d\n", "XOR", DST(i), SRC1(i), SRC2(i));
      break;
   case SHL:
      printf("%s I%d I%d I%d\n", "SHL", DST(i), SRC1(i), SRC2(i));
      break;
   case SHR:
      printf("%s I%d I%d I%d\n", "SHR", DST(i), SRC1(i), SRC2(i));
      break;
   case ASR:
      printf("%s I%d I%d I%d\n", "ASR", DST(i), SRC1(i), SRC2(i));
      break;
   case FARG:
      printf("%s F%d FA%d\n", "FARG", DST(i), SRC1(i));
      break;
   case FLOCAL:
      printf("%s %d\n", "FLOCAL", DST(i));
      break;
   case FCOPY:
      printf("%s FA%d F%d\n", "FCOPY", DST(i), SRC1(i));
      break;
   case FLDK:
      printf("%s F%d %d\n", "FLDK", DST(i), IMM16(i));
      break;
   case FEQ:
      printf("%s I%d F%d F%d\n", "FEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case FNEQ:
      printf("%s I%d F%d F%d\n", "FNEQ", DST(i), SRC1(i), SRC2(i));
      break;
   case FLT:
      printf("%s I%d F%d F%d\n", "FLT", DST(i), SRC1(i), SRC2(i));
      break;
   case FLE:
      printf("%s I%d F%d F%d\n", "FLE", DST(i), SRC1(i), SRC2(i));
      break;
   case FGT:
      printf("%s I%d F%d F%d\n", "FGT", DST(i), SRC1(i), SRC2(i));
      break;
   case FGE:
      printf("%s I%d F%d F%d\n", "FGE", DST(i), SRC1(i), SRC2(i));
      break;
   case FADD:
      printf("%s F%d F%d F%d\n", "FADD", DST(i), SRC1(i), SRC2(i));
      break;
   case FSUB:
      printf("%s F%d F%d F%d\n", "FSUB", DST(i), SRC1(i), SRC2(i));
      break;
   case FMUL:
      printf("%s F%d F%d F%d\n", "FMUL", DST(i), SRC1(i), SRC2(i));
      break;
   case FDIV:
      printf("%s F%d F%d F%d\n", "FDIV", DST(i), SRC1(i), SRC2(i));
      break;

   default:
      printf("UNKNOWN (0x%08x)\n", i);
      break;
   }
}

