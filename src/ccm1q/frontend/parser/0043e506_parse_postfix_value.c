/* 0043e506 parse_postfix_value (READ: parse_postfix_expression with its pending indirection applied) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl parse_postfix_expression(int, _BYTE *, _DWORD) __asm__("FUN_0043e553");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
int __cdecl parse_postfix_value(int parse_flags) __asm__("FUN_0043e506");

int __cdecl parse_postfix_value(int parse_flags)
{
  _BYTE *node; // [esp+Ch] [ebp-8h]
  _BYTE pending[4]; // [esp+10h] [ebp-4h] BYREF

  node = (_BYTE *)parse_postfix_expression(parse_flags, pending, 0);
  if ( pending[0] )
    return make_indirection(node);
  else
    return (int)node;
}
