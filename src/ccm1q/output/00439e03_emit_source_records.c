/* 00439e03 emit_source_records (READ: toobj of the unit's source symbol (internal_symbol_head) and once of the next, its directory symbol (class 101), each marked +8 bit 8) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl toobj(int, _DWORD) __asm__("FUN_0047bd6f");
extern int internal_symbol_head __asm__("DAT_004bcc28");
int emit_source_records() __asm__("FUN_00439e03");

int emit_source_records()
{
  int result; // eax
  int *source_symbol; // [esp+Ch] [ebp-8h]
  int directory_symbol; // [esp+10h] [ebp-4h]

  toobj(internal_symbol_head, 0);
  source_symbol = (int *)internal_symbol_head;
  *(_DWORD *)(internal_symbol_head + 8) |= 8u;
  result = *source_symbol;
  directory_symbol = *source_symbol;
  if ( *source_symbol )
  {
    result = *(char *)(directory_symbol + 20);
    if ( result == 101 )
    {
      result = *source_symbol;
      if ( (*(_BYTE *)(directory_symbol + 8) & 8) == 0 )
      {
        toobj(directory_symbol, 0);
        *(_DWORD *)(directory_symbol + 8) |= 8u;
        return directory_symbol;
      }
    }
  }
  return result;
}
