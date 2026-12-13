#include "compiler_abi.h"

extern int opcode_present;
extern char wanted_opcode;
void opcode_present_callback(SdsExpression *node)
{
  if ( (char)node->opcode == wanted_opcode )
    opcode_present = 1;
}
