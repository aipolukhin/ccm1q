/* 0040b717 make_ternary_node (READ: a node with the opcode, left, right, third and the type) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern _DWORD __cdecl copy_words8(_DWORD *, int) __asm__("FUN_004291da");
int __cdecl make_ternary_node(char opcode, int left_word, int right_word, int third_word, int result_type) __asm__("FUN_0040b717");

int __cdecl make_ternary_node(char opcode, int left_word, int right_word, int third_word, int result_type)
{
  SdsNodeCandidate *allocated_node; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *node; // [esp+10h] [ebp-4h]

  node_allocate(&allocated_node);
  node = allocated_node;
  allocated_node->opcode = opcode;
  node->value_or_left_1c = left_word;
  node->value_hi_or_right_20 = right_word;
  node->flags_or_third_24 = third_word;
  copy_words8((_DWORD *)&node->type_header, result_type);
  return (int)allocated_node;
}
