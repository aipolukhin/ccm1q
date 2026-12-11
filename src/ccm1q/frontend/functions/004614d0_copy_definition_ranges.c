/* 004614d0 copy_definition_ranges (READ: phase "scrubbing expressions": each definition item (k[3] 0) takes its variable's +88/+92) */
#include "ccm1q_raw.h"
_DWORD *__cdecl copy_definition_ranges(_DWORD *first_block) __asm__("FUN_004614d0");

_DWORD *__cdecl copy_definition_ranges(_DWORD *first_block)
{
  _DWORD *next_block; // eax
  _DWORD *definition_item; // [esp+10h] [ebp-Ch]
  int statement; // [esp+14h] [ebp-8h]
  _DWORD *block; // [esp+18h] [ebp-4h]

  next_block = first_block;
  for ( block = first_block; block; block = (_DWORD *)*block )
  {
    for ( statement = block[6]; statement; statement = *(_DWORD *)(statement + 4) )
    {
      for ( definition_item = *(_DWORD **)(statement + 28); definition_item; definition_item = (_DWORD *)*definition_item )
      {
        /* Only definition items carry the two range words in this phase. */
        if ( !definition_item[3] )
        {
          definition_item[5] = *(_DWORD *)(definition_item[4] + 88);
          definition_item[6] = *(_DWORD *)(definition_item[4] + 92);
        }
      }
    }
    next_block = (_DWORD *)*block;
  }
  return next_block;
}
