/* 00421dc1 condition_code (READ: 00421e02 for a branch condition: the condition code) */
#include "ccm1q_raw.h"
extern int condition_never_code __asm__("DAT_004bc790");
extern char opt_1c __asm__("DAT_004be65c");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern int __cdecl test_condition(int, int) __asm__("FUN_00421e02");
int __cdecl condition_code(SdsTypeHeaderCandidate *condition_node, int jump_pair) __asm__("FUN_00421dc1");

int __cdecl condition_code(SdsTypeHeaderCandidate *condition_node, int jump_pair)
{
  if ( opt_1c )
    return condition_never_code;
  codegen_expression_root = condition_node;
  return test_condition((int)condition_node, jump_pair);
}
