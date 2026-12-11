/* 00444b90 statements_alias (READ: chkalias of two statements' uses) */
#include "ccm1q_raw.h"
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
int __cdecl statements_alias(int first_item, int second_item) __asm__("FUN_00444b90");

int __cdecl statements_alias(int first_item, int second_item)
{
  int second_alias_class; // [esp+Ch] [ebp-8h]
  int *second_reference; // [esp+10h] [ebp-4h]
  _DWORD *first_reference; // [esp+10h] [ebp-4h]

  for ( second_reference = *(int **)(second_item + 28); second_reference && !*((_BYTE *)second_reference + 39); second_reference = (int *)*second_reference )
    ;
  if ( second_reference )
  {
    second_alias_class = second_reference[3];
    for ( first_reference = *(_DWORD **)(first_item + 28); first_reference; first_reference = (_DWORD *)*first_reference )
    {
      if ( first_reference[3] && chkalias(second_alias_class, first_reference[3]) )
        return 1;
    }
  }
  return 0;
}
