/* 004405fd parse_unary_value (READ: parse_unary with its pending indirection applied (make_indirection)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl parse_unary(int, _BYTE *) __asm__("FUN_00440648");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
int __cdecl parse_unary_value(int parse_flags) __asm__("FUN_004405fd");

int __cdecl parse_unary_value(int parse_flags)
{
  SdsNodeCandidate *node; // [esp+Ch] [ebp-8h]
  _BYTE pending[4]; // [esp+10h] [ebp-4h] BYREF

  node = parse_unary(parse_flags, pending);
  if ( pending[0] )
    return make_indirection(node);
  else
    return (int)node;
}
