/* 00484919 expressions_equal (READ: structural tree equality with type checks by mode, commutative operands crosswise) */
#include "ccm1q_raw.h"
extern BOOL __cdecl types_compatible(_BYTE *, _BYTE *) __asm__("FUN_00489a91");
extern BOOL __cdecl same_type_class(_BYTE *left_address, _BYTE *right_address) __asm__("FUN_00484806");
extern int compare_saw_volatile __asm__("DAT_004bb8ac");
extern _DWORD __cdecl ispvol(_DWORD) __asm__("FUN_00485f64");
extern int __cdecl ccm_compare_fp(int, int) __asm__("FUN_0048fbc8");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl expressions_equal(int left_address, int right_address, int comparison_mode) __asm__("FUN_00484919");

int __cdecl expressions_equal(int left_address, int right_address, int comparison_mode)
{
  int right_operands_equal; // [esp+Ch] [ebp-14h]
  int right_node_address; // [esp+10h] [ebp-10h]
  int left_node_address; // [esp+14h] [ebp-Ch]
  char exchanged; // [esp+18h] [ebp-8h]
  int opcode; // [esp+1Ch] [ebp-4h]

  if ( !left_address || !right_address )
    return right_address == left_address;
  left_node_address = left_address;
  right_node_address = right_address;
  opcode = *(char *)(left_address + 10);
  if ( *(char *)(right_address + 10) != opcode )
    return 0;
  if ( opcode == 18 && *(_DWORD *)(right_address + 36) != *(_DWORD *)(left_address + 36) )
    return 0;
  if ( !comparison_mode && !types_compatible((_BYTE *)right_address, (_BYTE *)left_address) )
    return 0;
  if ( comparison_mode == 1 && !same_type_class((_BYTE *)right_address, (_BYTE *)left_address) )
    return 0;
  if ( opcode == 19 )
  {
    if ( ((*(_BYTE *)(left_address + 8) & 0x30 ^ (unsigned __int8)*(_WORD *)(right_address + 8)) & 0x30) != 0 )
      return 0;
    if ( ispvol(*(_DWORD *)(left_address + 28)) || ispvol(*(_DWORD *)(right_address + 28)) )
      compare_saw_volatile = 1;
    left_node_address = left_address;
    right_node_address = right_address;
  }
  switch ( opcode )
  {
    case 4:
    case 14:
      return 1;
    case 10:
    case 5:
      return *(_DWORD *)(right_node_address + 28) == *(_DWORD *)(left_node_address + 28);
    case 8:
      if ( ccm_header_is_floating((_BYTE *)left_node_address) )
        return ccm_compare_fp(left_node_address + 28, right_node_address + 28) == 0;
      else
        return ((*(_BYTE *)(left_node_address + 8) & 8 ^ (unsigned __int8)*(_WORD *)(right_node_address + 8)) & 8) == 0
            && *(_DWORD *)(right_node_address + 28) == *(_DWORD *)(left_node_address + 28);
    case 12:
    case 13:
    case 9:
      return *(_DWORD *)(right_node_address + 28) == *(_DWORD *)(left_node_address + 28) && *(_DWORD *)(right_node_address + 32) == *(_DWORD *)(left_node_address + 32);
    default:
      if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
      {
        return 0;
      }
      else
      {
        if ( opcode == 19 && ((*(_BYTE *)(left_node_address + 8) & 3 ^ (unsigned __int8)*(_WORD *)(right_node_address + 8)) & 3) != 0 )
          return 0;
        if ( (opcode == 48 || opcode == 31) && *(_DWORD *)(right_node_address + 36) != *(_DWORD *)(left_node_address + 36) )
          return 0;
        exchanged = 0;
        if ( !expressions_equal(*(_DWORD *)(left_node_address + 28), *(_DWORD *)(right_node_address + 28), 1) )
        {
          if ( (backend_opcode_class_flags[opcode] & 0x40) == 0
            || opcode != 72 && opcode != 74 && opcode != 76 && opcode != 77 && opcode != 85 && opcode != 84 && opcode != 83 && opcode != 66
            || !expressions_equal(*(_DWORD *)(left_address + 32), *(_DWORD *)(right_address + 28), 1) )
          {
            return 0;
          }
          exchanged = 1;
        }
        if ( (backend_opcode_class_flags[opcode] & 0x20) != 0 )
        {
          return 1;
        }
        else
        {
          if ( exchanged )
            right_operands_equal = expressions_equal(*(_DWORD *)(left_address + 28), *(_DWORD *)(right_address + 32), 1);
          else
            right_operands_equal = expressions_equal(*(_DWORD *)(left_address + 32), *(_DWORD *)(right_address + 32), 1);
          if ( right_operands_equal )
          {
            if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
              return 1;
            else
              return expressions_equal(*(_DWORD *)(left_address + 36), *(_DWORD *)(right_address + 36), 1);
          }
          else
          {
            return 0;
          }
        }
      }
  }
}
