/* 004291f5. Allocate and link an internal symbol, then hash its name when requested. */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *symbol_pool __asm__("DAT_004a2b24");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int internal_symbol_head __asm__("DAT_004bcc28");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern char current_storage_class __asm__("DAT_004bdc14");
extern int __cdecl identifier_hash(const char *identifier) __asm__("FUN_0047b5b9");
extern int identifier_buckets[256] __asm__("DAT_004bc820");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
_DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *name, char symbol_class, int hash_it) __asm__("FUN_004291f5");

_DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *name, char symbol_class, int hash_it)
{
  int allocated_address;
  int bucket; // eax
  size_t symbol_bytes; // [esp+Ch] [ebp-10h]
  int symbol; // [esp+14h] [ebp-8h]
  int symbol_flags; // [esp+18h] [ebp-4h]

  if ( name )
  {
    symbol_flags = 64;
    symbol_bytes = lib_strlen(name) + 52;
    allocated_address = bufd_ptrs(symbol_pool, symbol_bytes);
  }
  else
  {
    symbol_flags = 0;
    allocated_address = bufd_ptrs(symbol_pool, 24);
  }
  *symbol_out = allocated_address;
  if ( internal_symbol_tail )
    *(_DWORD *)internal_symbol_tail = *symbol_out;
  else
    internal_symbol_head = *symbol_out;
  internal_symbol_tail = *symbol_out;
  symbol = *symbol_out;
  *(_DWORD *)symbol = 0;
  *(_DWORD *)(symbol + 4) = 0;
  *(_WORD *)(symbol + 16) = *(_WORD *)scope_stack_top;
  *(_DWORD *)(symbol + 12) = 0;
  *(_WORD *)(symbol + 18) = 0;
  *(_BYTE *)(symbol + 20) = symbol_class;
  *(_BYTE *)(symbol + 21) = current_storage_class;
  *(_DWORD *)(symbol + 8) = symbol_flags;
  if ( (symbol_flags & 0x40) != 0 )
  {
    *(_BYTE *)(symbol + 24) = 0;
    *(_BYTE *)(symbol + 25) = 0;
    *(_WORD *)(symbol + 26) = 0;
    *(_DWORD *)(symbol + 32) = 0;
    if ( hash_it && *name )
    {
      bucket = identifier_hash(name);
      *(_DWORD *)(symbol + 32) = identifier_buckets[bucket];
      identifier_buckets[bucket] = *symbol_out;
    }
    lib_strcpy((char *)(symbol + 48), name);
  }
  return symbol_out;
}
