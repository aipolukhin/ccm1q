/* 004553a0 make_typed_constant (READ: allocates a node (0042977c), opcode 8 (CONST), value value, type source_type, normalize_constant) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
int __cdecl make_typed_constant(int value, const SdsTypeHeaderCandidate *source_type) __asm__("FUN_004553a0");

int __cdecl make_typed_constant(int value, const SdsTypeHeaderCandidate *source_type)
{
  SdsNodeCandidate *allocated;
  SdsNodeCandidate *node = *node_allocate(&allocated);

  node->opcode = 8;
  node->value_or_left_1c = value;
  node->type_header = *source_type;
  normalize_constant(node);
  return (int)allocated;
}
