/* 0044f8ea split_compound_assignment (READ: an op-assign (class flags 0x40 and 4) of arithmetic (or pointer) left and arithmetic right of different type classes becomes left = (left op right) converted to the left type (opcode 51), crunched with flags 16) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern _DWORD __cdecl header_is_bit_field(_DWORD *) __asm__("FUN_00485acf");
extern _DWORD __cdecl header_is_arithmetic(int) __asm__("FUN_00485b6f");
extern _DWORD __cdecl header_is_pointer(_DWORD *) __asm__("FUN_00485bb3");
extern _DWORD __cdecl backend_type_class(_DWORD *) __asm__("FUN_00486135");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern int __cdecl backend_clone_expression_form(int a1, int a2) __asm__("FUN_004215d8");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern _DWORD __cdecl ccm1q_node_construct(int, int, int) __asm__("FUN_0040e67a");
extern _DWORD __cdecl backend_convert_expression_type(int, _DWORD *) __asm__("FUN_00489c3c");
extern int __cdecl crunch(int a1, int a2, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
int __cdecl split_compound_assignment(int assign_node) __asm__("FUN_0044f8ea");

int __cdecl split_compound_assignment(int assign_node)
{
  int right_class; // ebx
  int operation_node; // eax
  int plain_opcode; // [esp+Ch] [ebp-28h]
  _DWORD *left_operand; // [esp+10h] [ebp-24h]
  _DWORD left_type[2]; // [esp+18h] [ebp-1Ch] BYREF
  int node_view; // [esp+20h] [ebp-14h]
  int assign_opcode; // [esp+24h] [ebp-10h]
  int right_operand; // [esp+28h] [ebp-Ch]
  int left_clone; // [esp+2Ch] [ebp-8h]
  int right_type_view; // [esp+30h] [ebp-4h]

  node_view = assign_node;
  assign_opcode = *(char *)(assign_node + 10);
  if ( (backend_opcode_class_flags[assign_opcode] & 0x40) == 0 || (backend_opcode_class_flags[assign_opcode] & 4) == 0 )
    return 0;
  left_operand = *(_DWORD **)(node_view + 28);
  right_operand = *(_DWORD *)(node_view + 32);
  right_type_view = right_operand;
  if ( (assign_opcode == 67 || assign_opcode == 68) && !header_is_bit_field(left_operand) )
    return 0;
  if ( !header_is_arithmetic(left_operand) && !header_is_pointer(left_operand) )
    return 0;
  if ( !header_is_arithmetic(right_type_view) )
    return 0;
  right_class = backend_type_class(right_type_view);
  if ( right_class == backend_type_class(left_operand) )
    return 0;
  for ( plain_opcode = 0; plain_opcode < 98 && (plain_opcode == 76 || plain_opcode == 77 || backend_normalized_opcodes[plain_opcode] != assign_opcode); ++plain_opcode )
    ;
  if ( plain_opcode >= 98 )
    return 0;
  left_clone = backend_clone_expression_form((int)left_operand, 0);
  copy_words8(left_type, left_operand);
  operation_node = ccm1q_node_construct(plain_opcode, left_clone, right_operand);
  right_operand = backend_convert_expression_type(operation_node, left_type);
  node_view = assign_node;
  *(_BYTE *)(assign_node + 10) = 51;
  *(_DWORD *)(node_view + 32) = right_operand;
  crunch(assign_node, 0, 16, nullptr, 0, nullptr);
  return 1;
}
