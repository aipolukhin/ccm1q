/* 004858ba set_derivation (READ: entry a2 of a type table (relative to the index) := {kind a3, value a4}; entry 0 of an inline type sets the index to -kind) */
#include "ccm1q_raw.h"
int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");

int __cdecl set_derivation(int header, int entry, int kind, int payload)
{
  _DWORD *entry_words; // [esp+Ch] [ebp-4h]

  if ( *(__int16 *)(header + 2) >= 0 )
  {
    entry_words = (_DWORD *)(8 * entry + 8 * *(__int16 *)(header + 2) + *(_DWORD *)(header + 4));
  }
  else
  {
    if ( !entry )
    {
      *(_WORD *)(header + 2) = -(__int16)kind;
      return -kind;
    }
    entry_words = (_DWORD *)(8 * entry - 8 + *(_DWORD *)(header + 4));
  }
  *entry_words = kind;
  entry_words[1] = payload;
  return payload;
}
