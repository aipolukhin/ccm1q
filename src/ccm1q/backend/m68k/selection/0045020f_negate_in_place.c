/* 0045020f negate_in_place (READ: the node replaced by make_logical_not of its copy) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
ccm1q_node_candidate *__cdecl negate_in_place(ccm1q_node_candidate *destination) __asm__("FUN_0045020f");

ccm1q_node_candidate *__cdecl negate_in_place(ccm1q_node_candidate *destination)
{
  SdsNodeCandidate *copy; // eax
  ccm1q_node_candidate *negated; // [esp+Ch] [ebp-4h]

  copy = backend_copy_expression_node(destination);
  negated = (ccm1q_node_candidate *)make_logical_not(copy);
  copy_words48(destination, negated);
  return destination;
}
