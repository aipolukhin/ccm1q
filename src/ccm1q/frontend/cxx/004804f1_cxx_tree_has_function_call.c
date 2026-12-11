/* 004804f1 cxx_tree_has_function_call (READ: IDA. Checks for a function call using the opcode flags and visits only the operand slots allowed for each node.) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *expression) __asm__("FUN_004804f1");

BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *expression)
{
  int node_opcode;

  if ( !expression )
    return 0;
  node_opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[node_opcode] & 0x10) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[node_opcode] & 2) != 0 )
    return 1;
  if ( cxx_tree_has_function_call((SdsNodeCandidate *)expression->value_or_left_1c) )
    return 1;
  if ( (backend_opcode_class_flags[node_opcode] & 0x20) == 0 && cxx_tree_has_function_call((SdsNodeCandidate *)expression->value_hi_or_right_20) )
    return 1;
  return (node_opcode == 96 || node_opcode == 97) && cxx_tree_has_function_call((SdsNodeCandidate *)expression->flags_or_third_24);
}
