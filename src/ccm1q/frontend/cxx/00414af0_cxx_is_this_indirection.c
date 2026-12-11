/* 00414af0 cxx_is_this_indirection (READ: IDA. Recognizes the indirection of a symbol named this with a matching type.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a2594[] __asm__("DAT_004a2594");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
BOOL __cdecl cxx_is_this_indirection(int expression) __asm__("FUN_00414af0");

BOOL __cdecl cxx_is_this_indirection(int expression)
{
  BOOL result;
  _DWORD dereferenced_type[2];
  _DWORD *child;

  result = false;
  if ( expression )
  {
    child = (_DWORD *)expression;
    if ( *(_BYTE *)(expression + 10) == 19 )
    {
      copy_words8(dereferenced_type, child);
      child = (_DWORD *)child[7];
      if ( *((_BYTE *)child + 10) == 9
        && !lib_strcmp((const char *)(child[7] + 48), ccm1q_ref_004a2594)
        && types_assignable(dereferenced_type, (_DWORD *)(child[7] + 24), 0) )
      {
        return true;
      }
    }
  }
  return result;
}
