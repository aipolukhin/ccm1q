/* 0048587c set_derivation_at (READ: entry a2 past the type's index := {kind, value} (no inline case)) */
#include "ccm1q_raw.h"
int __cdecl set_derivation_at(int header, int entry, int kind, int payload) __asm__("FUN_0048587c");

int __cdecl set_derivation_at(int header, int entry, int kind, int payload)
{
  _DWORD *entry_words; // [esp+Ch] [ebp-4h]

  entry_words = (_DWORD *)(8 * entry + 8 * *(__int16 *)(header + 2) + *(_DWORD *)(header + 4));
  *entry_words = kind;
  entry_words[1] = payload;
  return payload;
}
