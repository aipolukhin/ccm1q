/* 00420e1a operand_reusable (READ: a REG left (-1, or a register not in the right tree) or an opcode-19 left with no 19 in the right tree) */
#include "ccm1q_raw.h"
extern int __cdecl find_register_node(int a1, int a2) __asm__("FUN_00420a13");
extern int __cdecl tree_has_opcode19(int a1) __asm__("FUN_00420d9e");
BOOL __cdecl operand_reusable(int expression) __asm__("FUN_00420e1a");

BOOL __cdecl operand_reusable(int expression)
{
  int left_operand; // [esp+18h] [ebp-Ch]
  int right_operand; // [esp+1Ch] [ebp-8h]
  int left_opcode; // [esp+20h] [ebp-4h]

  right_operand = *(_DWORD *)(expression + 32);
  left_operand = *(_DWORD *)(expression + 28);
  left_opcode = *(char *)(left_operand + 10);
  if ( left_opcode == 10 && (*(_DWORD *)(left_operand + 28) == -1 || !find_register_node(right_operand, *(_DWORD *)(left_operand + 28))) )
    return 1;
  return left_opcode == 19 && !tree_has_opcode19(right_operand);
}
