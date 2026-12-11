/* 00454f77 make_symbol_101 (READ: an internal symbol of class 101 without a name (ccm_create_internal_symbol) whose +4 is the value given, the value it) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
int __cdecl make_symbol_101(int symbol_word) __asm__("FUN_00454f77");

int __cdecl make_symbol_101(int symbol_word)
{
  _DWORD *slot; // [esp+Ch] [ebp-8h]
  int symbol_slot; // [esp+10h] [ebp-4h] BYREF

  slot = ccm_create_internal_symbol(&symbol_slot, nullptr, 101, 0);
  *(_DWORD *)(*slot + 4) = symbol_word;
  return symbol_word;
}
