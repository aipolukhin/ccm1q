/* 0040b97b effects_of (READ: only_effects with the expression's pending list attached at +0x10) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl only_effects(int, int *) __asm__("FUN_0040b9c6");
int __cdecl effects_of(int effects_expression) __asm__("FUN_0040b97b");

int __cdecl effects_of(int effects_expression)
{
  int pending; // [esp+Ch] [ebp-4h] BYREF
  int effects_found; // [esp+18h] [ebp+8h]

  pending = 0;
  effects_found = only_effects(effects_expression, &pending);
  if ( !effects_found )
    return pending;
  *(_DWORD *)(effects_found + 16) = pending;
  return effects_found;
}
