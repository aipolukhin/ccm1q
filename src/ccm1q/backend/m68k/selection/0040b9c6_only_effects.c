/* 0040b9c6 only_effects (READ: string "only effects": the side-effecting parts of an expression, pure parts dropped, binary operands joined by a comma) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm1q_construct_49_50(int, _DWORD, int) __asm__("FUN_0040d010");
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol(int) __asm__("FUN_00485f64");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
extern int __cdecl effects_of(int) __asm__("FUN_0040b97b");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_i_only_effects[] __asm__("s_i_only_effects_%d_004a1ac8");
int __cdecl only_effects(int effects_expression, _DWORD *pending_out) __asm__("FUN_0040b9c6");

int __cdecl only_effects(int effects_expression, _DWORD *pending_out)
{
  int pending_list; // [esp+Ch] [ebp-20h]
  int third_effects; // [esp+10h] [ebp-1Ch]
  _DWORD *right_effects; // [esp+14h] [ebp-18h]
  int middle_effects; // [esp+14h] [ebp-18h]
  _DWORD right_type[2]; // [esp+18h] [ebp-14h] BYREF
  int left_effects; // [esp+20h] [ebp-Ch]
  int *decayed; // [esp+24h] [ebp-8h]
  int decayed_opcode; // [esp+28h] [ebp-4h]
  int *decayed_node; // [esp+34h] [ebp+8h]

  if ( !effects_expression )
    return 0;
  pending_list = *(_DWORD *)(effects_expression + 16);
  if ( pending_list )
  {
    if ( *pending_out )
      *pending_out = ccm1q_construct_49_50(49, *pending_out, pending_list);
    else
      *pending_out = pending_list;
    *(_DWORD *)(effects_expression + 16) = 0;
  }
  decayed_node = (int *)decay_operand((_BYTE *)effects_expression);
  decayed = decayed_node;
  decayed_opcode = *((char *)decayed_node + 10);
  if ( (backend_opcode_class_flags[decayed_opcode] & 0x10) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[decayed_opcode] & 0x86) != 0
    || decayed_opcode == 19 && ispvol(decayed[7])
    || decayed_opcode == 32
    || decayed_opcode == 92
    || decayed_opcode == 93
    || decayed_opcode == 33 )
  {
    return (int)decayed_node;
  }
  if ( (backend_opcode_class_flags[decayed_opcode] & 0x20) != 0 )
    return only_effects(decayed[7], pending_out);
  if ( (backend_opcode_class_flags[decayed_opcode] & 0x40) != 0 )
  {
    left_effects = only_effects(decayed[7], pending_out);
    right_effects = (_DWORD *)only_effects(decayed_node[8], pending_out);
    if ( left_effects )
    {
      if ( right_effects )
      {
        copy_words8(right_type, right_effects);
        return make_node(49, left_effects, (int)right_effects, (int)right_type);
      }
      else
      {
        return left_effects;
      }
    }
    else
    {
      return (int)right_effects;
    }
  }
  else if ( decayed_opcode == 96 || decayed_opcode == 97 )
  {
    middle_effects = effects_of(decayed[8]);
    third_effects = effects_of(decayed_node[9]);
    if ( middle_effects || third_effects )
    {
      decayed = decayed_node;
      *((_BYTE *)decayed_node + 10) = 97;
      decayed[8] = middle_effects;
      decayed[9] = third_effects;
      return (int)decayed_node;
    }
    else
    {
      return only_effects(decayed_node[7], pending_out);
    }
  }
  else
  {
    return ccm1q_table_failure(str_i_only_effects, decayed_opcode);
  }
}
