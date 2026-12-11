/* 00421931 copy_expression_tree (READ: deep copy: backend_copy_expression_node on the node, flag 0x80 cleared, children at +0x10/+0x1c/+0x20/+0x24 copied by the opcode class flags 0x10/0x20/0x40) */
#include "ccm1q_raw.h"
extern void *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
_WORD *__cdecl copy_expression_tree(_DWORD *expression) __asm__("FUN_00421931");

_WORD *__cdecl copy_expression_tree(_DWORD *expression)
{
  const SdsNodeCandidate *original = (const SdsNodeCandidate *)expression;
  SdsNodeCandidate *copy;
  int opcode; // [esp+14h] [ebp-4h]

  if ( !expression )
    return nullptr;
  copy = backend_copy_expression_node(expression);
  copy->flags_candidate &= ~0x80u;
  copy->pending_effects_10 = (unsigned int)copy_expression_tree((_DWORD *)original->pending_effects_10);
  opcode = (signed char)copy->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
  {
    copy->value_or_left_1c = (unsigned int)copy_expression_tree((_DWORD *)original->value_or_left_1c);
    if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
    {
      copy->value_hi_or_right_20 = (unsigned int)copy_expression_tree((_DWORD *)original->value_hi_or_right_20);
      if ( (backend_opcode_class_flags[opcode] & 0x40) == 0 )
        copy->flags_or_third_24 = (unsigned int)copy_expression_tree((_DWORD *)original->flags_or_third_24);
    }
  }
  return (_WORD *)copy;
}
