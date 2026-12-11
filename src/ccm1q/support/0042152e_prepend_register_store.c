/* 0042152e BINARY: make the register store the left arm of a comma node. */
#include "ccm1q_raw.h"

extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source) __asm__("FUN_00455323");
extern int __cdecl ccm_make_register_store(int destination, int register_id) __asm__("FUN_004214e2");
SdsNodeCandidate *__cdecl prepend_register_store(SdsNodeCandidate *node, SdsNodeCandidate *destination, unsigned int register_id) __asm__("FUN_0042152e");

SdsNodeCandidate *__cdecl prepend_register_store(SdsNodeCandidate *node, SdsNodeCandidate *destination, unsigned int register_id)
{
  SdsNodeCandidate *original_expression = backend_copy_expression_node(node);
  int store = ccm_make_register_store((int)destination, register_id);
  node->opcode = 49;
  node->value_or_left_1c = store;
  node->value_hi_or_right_20 = (unsigned int)original_expression;
  return original_expression;
}
