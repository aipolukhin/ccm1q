/* 0040b6ba make_node (READ: allocates a node: opcode, left/value, right, type header) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern _DWORD __cdecl copy_words8(_DWORD *, int) __asm__("FUN_004291da");
int __cdecl make_node(char opcode, int left_word, int right_word, int result_type) __asm__("FUN_0040b6ba");

int __cdecl make_node(char opcode, int left_word, int right_word, int result_type)
{
  SdsNodeCandidate *allocated_node; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *node; // [esp+10h] [ebp-4h]

  node_allocate(&allocated_node);
  node = allocated_node;
  allocated_node->opcode = opcode;
  node->value_or_left_1c = left_word;
  node->value_hi_or_right_20 = right_word;
  node->flags_or_third_24 = 0;
  copy_words8((_DWORD *)&node->type_header, result_type);
  return (int)allocated_node;
}
