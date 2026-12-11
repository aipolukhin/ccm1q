/* 00454833 name_in_list (READ: a name among the named records (DAT_004b8688 by +0x20, names at +0x30) while the list is kept (DAT_004a7b78)) */
#include "ccm1q_raw.h"
extern char name_list_kept __asm__("DAT_004a7b78");
extern int name_list_head __asm__("DAT_004b8688");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
int __cdecl name_in_list(char *Str2) __asm__("FUN_00454833");

int __cdecl name_in_list(char *Str2)
{
  int i; // [esp+10h] [ebp-4h]

  if ( !name_list_kept )
    return 0;
  for ( i = name_list_head; i; i = *(_DWORD *)(i + 32) )
  {
    if ( !lib_strcmp((const char *)(i + 48), Str2) )
      return 1;
  }
  return 0;
}
