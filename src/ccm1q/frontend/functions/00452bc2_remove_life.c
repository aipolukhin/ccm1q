/* 00452bc2 remove_life (BINARY_TAG: string remove_life) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_remove_life[] __asm__("s_remove_life_004a7b20");
int __cdecl remove_life(_DWORD *list, _DWORD *life) __asm__("FUN_00452bc2");

int __cdecl remove_life(_DWORD *list, _DWORD *life)
{
  _DWORD *cell; // [esp+10h] [ebp-8h]
  _DWORD *link_cell; // [esp+14h] [ebp-4h]

  for ( link_cell = list; list; link_cell = (_DWORD *)*link_cell )
  {
    cell = (_DWORD *)*link_cell;
    if ( *(_BYTE *)(*link_cell + 20) != 81 || cell == life )
      break;
  }
  if ( cell != life )
    return ccm_template_error(str_remove_life);
  *link_cell = *cell;
  --list[1];
  return (int)list;
}
