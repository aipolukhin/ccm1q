/* 0043d7f1 simple_address_operand (READ: an address register plus a constant (or a 25 over a 12), else a leaf class other than -2 and no float CONST) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_is_address_register_id(int register_id) __asm__("FUN_00471155");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl leaf_operand_class(SdsNodeCandidate *node, void **payload_output) __asm__("FUN_0043d150");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
int __cdecl simple_address_operand(SdsNodeCandidate *node) __asm__("FUN_0043d7f1");

int __cdecl simple_address_operand(SdsNodeCandidate *node)
{
  SdsNodeCandidate *left_operand; // [esp+14h] [ebp-Ch]
  SdsNodeCandidate *right_operand; // [esp+18h] [ebp-8h]
  SdsNodeCandidate *right_offset; // [esp+1Ch] [ebp-4h]
  SdsNodeCandidate *left_offset; // [esp+1Ch] [ebp-4h]

  if ( (ccm_header_is_integer(&node->type_header) || header_is_pointer(&node->type_header)) && node->opcode == 72 )
  {
    left_operand = (SdsNodeCandidate *)node->value_or_left_1c;
    if ( left_operand->opcode == 10 && ccm_is_address_register_id(left_operand->value_or_left_1c) )
    {
      right_offset = (SdsNodeCandidate *)node->value_hi_or_right_20;
      if ( right_offset->opcode == 8 )
        return 1;
      if ( right_offset->opcode == 25 && *(_BYTE *)(right_offset->value_or_left_1c + 10) == 12 )
        return 1;
    }
    else
    {
      right_operand = (SdsNodeCandidate *)node->value_hi_or_right_20;
      if ( right_operand->opcode == 10 && ccm_is_address_register_id(right_operand->value_or_left_1c) )
      {
        left_offset = (SdsNodeCandidate *)node->value_or_left_1c;
        if ( left_offset->opcode == 8 )
          return 1;
        if ( left_offset->opcode == 25 && *(_BYTE *)(left_offset->value_or_left_1c + 10) == 12 )
          return 1;
      }
    }
  }
  return leaf_operand_class(node, nullptr) != -2 && (node->opcode != 8 || !ccm_header_is_floating(node));
}
