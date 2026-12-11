/* 0040b670 make_unary_node (READ: allocates a node (0042977c), opcode, left operand, the operand type copied) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 opcode, unsigned int operand_word, _DWORD *result_type) __asm__("FUN_0040b670");

SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 opcode, unsigned int operand_word, _DWORD *result_type)
{
  SdsNodeCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *unary_node; // [esp+10h] [ebp-4h]

  node_allocate(&output);
  unary_node = output;
  output->opcode = opcode;
  unary_node->value_or_left_1c = operand_word;
  copy_words8(unary_node, result_type);
  return output;
}
