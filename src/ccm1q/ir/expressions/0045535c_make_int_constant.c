/* 0045535c make_int_constant (READ: integer constant node) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
int __cdecl make_int_constant(int value) __asm__("FUN_0045535c");

int __cdecl make_int_constant(int value)
{
  SdsNodeCandidate *allocated;
  SdsNodeCandidate *node = *node_allocate(&allocated);

  node->opcode = 8;
  node->type_header.kind_qualifiers = 4;
  node->type_header.derivation_count = 0;
  node->value_or_left_1c = value;
  return (int)allocated;
}
