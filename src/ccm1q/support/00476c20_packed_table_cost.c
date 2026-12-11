/* 00476c20 packed_table_cost (READ: a switch packed table's costs: choose_narrow_shift (second record), the entries less the neighbours stepping by 1 << shift to the same target, power_of_two of that count) */
#include "ccm1q_raw.h"

/* Complete four-word iterator copied by47a241/47a0e0 and read by47a201/47a221. */
 typedef struct ccm_iterator16 { unsigned int index00; unsigned int chunk04; unsigned int relative08; unsigned int owner0c; } ccm_iterator16;
 typedef char iterator_size16[(sizeof(ccm_iterator16)==16)?1:-1];

extern int __cdecl choose_narrow_shift(int, _DWORD *, _DWORD *, unsigned __int8 **, int, int *) __asm__("FUN_0047a2dd");
extern ccm_iterator16 *__cdecl make_chunk_iterator(ccm_iterator16 *,unsigned int,unsigned int) __asm__("FUN_0047a241");
extern ccm_iterator16 *__cdecl next_chunk_iterator(ccm_iterator16 *,const ccm_iterator16 *) __asm__("FUN_0047a0e0");
extern int __cdecl chunk_entry_first(const ccm_iterator16 *) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second(const ccm_iterator16 *) __asm__("FUN_0047a221");
extern int *__cdecl power_of_two(int) __asm__("FUN_0048ff80");
_DWORD *__cdecl packed_table_cost(unsigned int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen) __asm__("FUN_00476c20");

_DWORD *__cdecl packed_table_cost(unsigned int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen)
{
  ccm_iterator16 current;
  ccm_iterator16 next;
  ccm_iterator16 advance_storage;
  ccm_iterator16 initial_storage;
  ccm_iterator16 *first_iterator; // eax
  ccm_iterator16 *following_iterator; // eax
  int next_key; // ebx
  int current_key; // eax
  int *entry_count_power; // eax
  _DWORD *result; // eax
  unsigned int entries; // [esp+40h] [ebp-2Ch]
  unsigned __int8 *row; // [esp+44h] [ebp-28h] BYREF
  unsigned int walk_index; // [esp+58h] [ebp-14h]
  int key_shift; // [esp+5Ch] [ebp-10h]
  unsigned int entries_left; // [esp+60h] [ebp-Ch]
  int next_target; // [esp+64h] [ebp-8h]
  int current_target; // [esp+68h] [ebp-4h]

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift(operand, first_sum, second_sum, &row, 1, chosen);
  entries_left = *(_DWORD *)(table + 60);
  entries = entries_left;
  walk_index = 0;
  if ( entries_left )
  {
    first_iterator = make_chunk_iterator(&initial_storage, table, 0);
    current.index00 = first_iterator->index00;
    current.chunk04 = first_iterator->chunk04;
    current.relative08 = first_iterator->relative08;
    current.owner0c = first_iterator->owner0c;
  }
  while ( walk_index + 1 < entries )
  {
    following_iterator = next_chunk_iterator(&advance_storage, &current);
    next.index00 = following_iterator->index00;
    next.chunk04 = following_iterator->chunk04;
    next.relative08 = following_iterator->relative08;
    next.owner0c = following_iterator->owner0c;
    next_key = chunk_entry_first(&next);
    current_key = chunk_entry_first(&current);
    if ( next_key - current_key == 1 << key_shift )
    {
      current_target = chunk_entry_second(&current);
      next_target = chunk_entry_second(&next);
      if ( next_target == current_target && entries_left > 2 )
        --entries_left;
    }
    current.index00 = next.index00;
    current.chunk04 = next.chunk04;
    current.relative08 = next.relative08;
    current.owner0c = next.owner0c;
    walk_index = next.index00;
  }
  *second_sum += *((_DWORD *)row + 17) + *((_DWORD *)row + 5) * ((3 * entries_left) >> 1);
  entry_count_power = power_of_two(entries_left);
  *first_sum += *((_DWORD *)row + 6) * entry_count_power[3];
  result = first_sum;
  if ( !*first_sum )
  {
    result = *((_DWORD **)row + 20);
    *first_sum = (unsigned int)(void *)result;
  }
  return result;
}
