#include <stdio.h>
#include "opcode.def"

int main() {
#define X(name, tok) \
puts("(?i:" #name ") { yylval.o = " #name "_OP; return " #tok "; }");
OP_CODE_LIST
#undef X
return 0;
}
