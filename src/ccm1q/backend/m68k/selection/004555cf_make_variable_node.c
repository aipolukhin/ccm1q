/* 004555cf make_variable_node (READ: allocates a node, opcode 9 (VARIABLE), type a pointer to the entry type (+0x18, make_pointer_type), +0x1c the entry) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");

SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry)
{
  SdsNodeCandidate *variable_node; // [esp+Ch] [ebp-8h] BYREF

  node_allocate(&variable_node);
  variable_node->opcode = 9;
  make_pointer_type(&((SdsNominalRecordCandidate *)symbol_entry)->type_header_18,
                    &variable_node->type_header);
  variable_node->value_or_left_1c = (unsigned int)symbol_entry;
  variable_node->value_hi_or_right_20 = 0;
  return variable_node;
}
