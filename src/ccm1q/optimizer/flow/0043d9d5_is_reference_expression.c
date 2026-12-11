/* 0043d9d5 is_reference_expression (READ: an indirection or a REG (dialect predicates under opt_50)) */
#include "ccm1q_raw.h"
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *) __asm__("FUN_0042c1dd");
BOOL __cdecl is_reference_expression(int node_address) __asm__("FUN_0043d9d5");

BOOL __cdecl is_reference_expression(int node_address)
{
  const SdsNodeCandidate *node = (const SdsNodeCandidate *)node_address;
  return node->opcode == 19 || node->opcode == 10
      || (opt_50_dialect && (cxx_find_indirection_operand(node) || cxx_is_class_conditional(node)));
}
