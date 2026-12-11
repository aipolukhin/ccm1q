/* 0040b773 make_typed_node (READ: a new node (node_allocate) of the opcode, left, right and third words given, its type header the one given (copy_words8)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
SdsNodeCandidate *__cdecl make_typed_node(int opcode, SdsNodeCandidate *left, SdsNodeCandidate *right, unsigned int auxiliary24, SdsTypeHeaderCandidate *result_type) __asm__("FUN_0040b773");

SdsNodeCandidate *__cdecl make_typed_node(
        int opcode,
        SdsNodeCandidate *left,
        SdsNodeCandidate *right,
        unsigned int auxiliary24,
        SdsTypeHeaderCandidate *result_type)
{
  SdsNodeCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *typed_node; // [esp+10h] [ebp-4h]

  node_allocate(&output);
  typed_node = output;
  output->opcode = opcode;
  typed_node->value_or_left_1c = (unsigned int)left;
  typed_node->value_hi_or_right_20 = (unsigned int)right;
  typed_node->flags_or_third_24 = auxiliary24;
  copy_words8(typed_node, result_type);
  return output;
}
