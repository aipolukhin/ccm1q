/* 004554f0 make_symbol_node (READ: allocates a node, opcode 12, the entry at +0x1c, offset 0, the type make_pointer_type of the given one) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **allocated) __asm__("FUN_0042977c");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *node) __asm__("FUN_00486adc");
SdsNodeCandidate *__cdecl make_symbol_node(SdsDerivationEntryCandidate *symbol, SdsTypeHeaderCandidate *source) __asm__("FUN_004554f0");

SdsNodeCandidate *__cdecl make_symbol_node(SdsDerivationEntryCandidate *symbol, SdsTypeHeaderCandidate *source)
{
  SdsNodeCandidate *allocated;
  SdsNodeCandidate *node = *node_allocate(&allocated);

  node->opcode = 12;
  node->value_or_left_1c = (unsigned int)symbol;
  node->value_hi_or_right_20 = 0;
  make_pointer_type(source, &node->type_header);
  return allocated;
}
