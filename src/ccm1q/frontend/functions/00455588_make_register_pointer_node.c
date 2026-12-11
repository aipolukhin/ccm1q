/* 00455588 make_register_pointer_node (READ: a REG allocated (10) of the entry typed a pointer to the type (make_pointer_type)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
SdsNodeCandidate *__cdecl make_register_pointer_node(unsigned int register_id, SdsTypeHeaderCandidate *source) __asm__("FUN_00455588");

SdsNodeCandidate *__cdecl make_register_pointer_node(unsigned int register_id, SdsTypeHeaderCandidate *source)
{
  SdsNodeCandidate *allocated;
  SdsNodeCandidate *node = *node_allocate(&allocated);

  node->opcode = 10;
  node->value_or_left_1c = register_id;
  make_pointer_type(source, &node->type_header);
  return allocated;
}
