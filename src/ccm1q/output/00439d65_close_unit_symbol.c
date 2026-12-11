/* 00439d65 close_unit_symbol (READ: the unit symbol marked (flag 8, with its class 101 next) for the <system> source without labels used, else an internal symbol of class 111) */
#include "ccm1q_raw.h"
extern int unit_symbol __asm__("DAT_004bdb7c");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern char labels_used __asm__("DAT_004bd6f8");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char str_system[] __asm__("s_<system>_004a6408");
void close_unit_symbol() __asm__("FUN_00439d65");

void close_unit_symbol()
{
  int *unit; // [esp+Ch] [ebp-8h]
  int next_symbol; // [esp+10h] [ebp-4h] BYREF

  if ( unit_symbol )
  {
    if ( !labels_used && !lib_strcmp(source_file_name, str_system) )
    {
      unit = (int *)unit_symbol;
      *(_DWORD *)(unit_symbol + 8) |= 8u;
      next_symbol = *unit;
      if ( next_symbol )
      {
        if ( *(_BYTE *)(next_symbol + 20) == 101 )
          *(_DWORD *)(next_symbol + 8) |= 8u;
      }
    }
    else
    {
      ccm_create_internal_symbol(&next_symbol, nullptr, 111, 0);
    }
  }
}
