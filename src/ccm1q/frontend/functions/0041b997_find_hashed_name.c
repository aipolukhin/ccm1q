/* 0041b997 find_hashed_name (READ: the halfword (+4) of the first entry of the bucket DAT_004b73e8[string_hash16] chain (+8) whose name (+0) is the string, else 0) */
#include "ccm1q_raw.h"
extern int keyword_buckets[16] __asm__("DAT_004b73e8");
extern int __cdecl string_hash16(_BYTE *a1) __asm__("FUN_0041b502");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
__int16 __cdecl find_hashed_name(char *Str2) __asm__("FUN_0041b997");

__int16 __cdecl find_hashed_name(char *Str2)
{
  int i; // [esp+Ch] [ebp-4h]

  for ( i = keyword_buckets[string_hash16(Str2)]; i; i = *(_DWORD *)(i + 8) )
  {
    if ( !lib_strcmp(*(const char **)i, Str2) )
      return *(_WORD *)(i + 4);
  }
  return 0;
}
