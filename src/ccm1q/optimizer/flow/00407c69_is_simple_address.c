/* 00407c69 is_simple_address (READ: a leaf, or an indirection of a leaf or VAR+CONST, not volatile) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol(int) __asm__("FUN_00485f64");
int __cdecl is_simple_address(int expression) __asm__("FUN_00407c69");

int __cdecl is_simple_address(int expression)
{
  const SdsNodeCandidate *node = (const SdsNodeCandidate *)expression;
  int left_opcode; // [esp+Ch] [ebp-Ch]
  int right_opcode; // [esp+10h] [ebp-8h]
  int expression_opcode; // [esp+14h] [ebp-4h]
  int address_opcode; // [esp+14h] [ebp-4h]
  const SdsNodeCandidate *indirect_address;

  expression_opcode = (signed char)node->opcode;
  if ( (backend_opcode_class_flags[expression_opcode] & 0x10) != 0 )
    return 1;
  if ( expression_opcode != 19 || ispvol((int)node->value_or_left_1c) )
    return 0;
  indirect_address = (const SdsNodeCandidate *)node->value_or_left_1c;
  address_opcode = (signed char)indirect_address->opcode;
  if ( (backend_opcode_class_flags[address_opcode] & 0x10) != 0 )
    return 1;
  if ( address_opcode == 72 )
  {
    const SdsNodeCandidate *left = (const SdsNodeCandidate *)indirect_address->value_or_left_1c;
    const SdsNodeCandidate *right = (const SdsNodeCandidate *)indirect_address->value_hi_or_right_20;
    left_opcode = (signed char)left->opcode;
    right_opcode = (signed char)right->opcode;
    if ( right_opcode == 8 && left_opcode == 9 )
      return 1;
    if ( left_opcode == 8 && right_opcode == 9 )
      return 1;
  }
  return 0;
}
