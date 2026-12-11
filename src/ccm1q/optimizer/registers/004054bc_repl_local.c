/* 004054bc repl_local (BINARY_TAG: string repl_local) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_repl_local[] __asm__("s_repl_local_004a165c");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl allocate_action_bytes(int, size_t) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
char *__cdecl repl_local(int action) __asm__("FUN_004054bc");

char *__cdecl repl_local(int action)
{
  size_t name_length; // eax
  int variable; // [esp+10h] [ebp-4h]

  if ( !*(_DWORD *)(action + 24) )
    ccm_template_error(str_repl_local);
  variable = *(_DWORD *)(action + 24);
  if ( *(_BYTE *)(variable + 20) == 102 && *(_DWORD *)(variable + 4) )
  {
    *(_BYTE *)(action + 21) = 20;
    return (char *)action;
  }
  else
  {
    *(_BYTE *)(action + 21) = 10;
    if ( *(_BYTE *)(variable + 20) == 97 )
    {
      *(_DWORD *)(action + 28) = *(_DWORD *)(variable + 4);
      *(_BYTE *)(action + 24) = 1;
    }
    else if ( *(_DWORD *)(variable + 4) )
    {
      *(_DWORD *)(action + 28) = -*(_DWORD *)(variable + 4);
      *(_BYTE *)(action + 24) = 2;
    }
    else
    {
      *(_BYTE *)(action + 24) = 4;
    }
    name_length = lib_strlen((const char *)(variable + 48));
    allocate_action_bytes(action + 32, name_length + 1);
    return lib_strcpy(*(char **)(action + 32), (const char *)(variable + 48));
  }
}
