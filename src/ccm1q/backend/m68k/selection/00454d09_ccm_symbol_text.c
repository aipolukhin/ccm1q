/* 00454d09. Mark a symbol as referenced and return its recorded name or generated label. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl gensym_stmt(_DWORD) __asm__("FUN_00405879");
extern _BYTE *__cdecl gensym(unsigned int a1) __asm__("FUN_004057f5");
_BYTE *__cdecl ccm_symbol_text(int symbol_address) __asm__("FUN_00454d09");

_BYTE *__cdecl ccm_symbol_text(int symbol_address)
{
  *(_DWORD *)(symbol_address + 8) |= 2u;
  if ( !*(_DWORD *)(symbol_address + 12) )
    return (_BYTE *)(symbol_address + 48);
  if ( (*(_BYTE *)(symbol_address + 8) & 4) != 0 )
    return (_BYTE *)gensym_stmt(*(_DWORD *)(symbol_address + 12));
  return gensym(*(_DWORD *)(symbol_address + 12));
}
