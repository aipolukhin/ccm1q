/* 00455541 make_register_node (READ: opcode 10 node with register index and type) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
int __cdecl make_register_node(int register_id, const SdsTypeHeaderCandidate *source_type) __asm__("FUN_00455541");

int __cdecl make_register_node(int register_id, const SdsTypeHeaderCandidate *source_type)
{
  SdsNodeCandidate *allocated;
  SdsNodeCandidate *node = *node_allocate(&allocated);

  node->opcode = 10;
  node->value_or_left_1c = register_id;
  node->type_header = *source_type;
  return (int)allocated;
}
