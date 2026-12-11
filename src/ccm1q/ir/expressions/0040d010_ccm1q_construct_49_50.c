/* 0040d010. Build the comma expression and preserve pending effects from both operands. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl effects_of(int) __asm__("FUN_0040b97b");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
int __cdecl ccm1q_construct_49_50(int comma_opcode, _BYTE *left_operand, _BYTE *right_operand) __asm__("FUN_0040d010");

int __cdecl ccm1q_construct_49_50(int comma_opcode, _BYTE *left_operand, _BYTE *right_operand)
{
  int comma_node; // eax
  int left_pending; // [esp+Ch] [ebp-10h]
  int right_pending; // [esp+10h] [ebp-Ch]
  _DWORD right_type[2]; // [esp+14h] [ebp-8h] BYREF
  _BYTE *decayed_left; // [esp+28h] [ebp+Ch]
  _DWORD *decayed_right; // [esp+2Ch] [ebp+10h]

  decayed_left = decay_operand(left_operand);
  decayed_right = decay_operand(right_operand);
  if ( comma_opcode == 50 )
  {
    right_pending = 0;
  }
  else
  {
    decayed_left = (_BYTE *)effects_of((int)decayed_left);
    if ( !decayed_left )
      return (int)decayed_right;
    left_pending = *((_DWORD *)decayed_left + 4);
    if ( left_pending )
    {
      *((_DWORD *)decayed_left + 4) = 0;
      decayed_left = (_BYTE *)ccm1q_construct_49_50(49, decayed_left, left_pending);
    }
    right_pending = decayed_right[4];
    decayed_right[4] = 0;
  }
  copy_words8(right_type, decayed_right);
  comma_node = make_node(comma_opcode, (int)decayed_left, (int)decayed_right, (int)right_type);
  *(_DWORD *)(comma_node + 16) = right_pending;
  return comma_node;
}
