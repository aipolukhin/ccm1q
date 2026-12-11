/* 00449a51 assign_indexed_action_indexes (BINARY_TAG: phase "Assigning indexed action indexes": each item +24 = 004495be(item)) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl action_event_index(int a1) __asm__("FUN_004495be");
int __cdecl assign_indexed_action_indexes(void *first_block) __asm__("FUN_00449a51");

int __cdecl assign_indexed_action_indexes(void *first_block)
{
  int result; // eax
  int j; // [esp+Ch] [ebp-10h]
  _DWORD *i; // [esp+18h] [ebp-4h]

  result = (int)first_block;
  for ( i = first_block; i; i = (_DWORD *)*i )
  {
    for ( j = i[6]; j; j = *(_DWORD *)(j + 4) )
      *(_DWORD *)(j + 24) = action_event_index(j);
    result = *i;
  }
  return result;
}
