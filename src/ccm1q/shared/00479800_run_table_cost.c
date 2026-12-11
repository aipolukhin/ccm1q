/* 00479800 run_table_cost (READ: a switch table's costs with runs of three or more neighbours stepping by 1 << shift to the same target taken back) */
#include "ccm1q_raw.h"

/* Complete four-word iterator copied by47a241/47a0e0 and read by47a201/47a221. */
 typedef struct ccm_iterator16 { unsigned int index00; unsigned int chunk04; unsigned int relative08; unsigned int owner0c; } ccm_iterator16;
 typedef char iterator_size16[(sizeof(ccm_iterator16)==16)?1:-1];

extern int __cdecl choose_narrow_shift(int, _DWORD *, _DWORD *, unsigned __int8 **, int, int *) __asm__("FUN_0047a2dd");
extern ccm_iterator16 *__cdecl make_chunk_iterator(ccm_iterator16 *,unsigned int,unsigned int) __asm__("FUN_0047a241");
extern ccm_iterator16 *__cdecl next_chunk_iterator(ccm_iterator16 *,const ccm_iterator16 *) __asm__("FUN_0047a0e0");
extern int __cdecl chunk_entry_first(const ccm_iterator16 *) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second(const ccm_iterator16 *) __asm__("FUN_0047a221");
unsigned int __cdecl run_table_cost(unsigned int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen) __asm__("FUN_00479800");

unsigned int __cdecl run_table_cost(unsigned int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen)
{
  ccm_iterator16 current;
  ccm_iterator16 next;
  ccm_iterator16 saved;
  ccm_iterator16 advance_storage;
  ccm_iterator16 lookahead_storage;
  ccm_iterator16 initial_storage;
  unsigned int result; // eax
  ccm_iterator16 *first_iterator; // eax
  ccm_iterator16 *lookahead_iterator; // eax
  int next_key; // ebx
  int current_key; // eax
  unsigned int saved_key; // eax
  unsigned int last_key; // eax
  unsigned int first_key; // eax
  ccm_iterator16 *following_iterator; // eax
  BOOL same_target; // [esp+1Ch] [ebp-74h]
  BOOL stepped; // [esp+20h] [ebp-70h]
  int next_target; // [esp+44h] [ebp-4Ch]
  int current_target; // [esp+48h] [ebp-48h]
  unsigned __int8 *row; // [esp+5Ch] [ebp-34h] BYREF
  unsigned int saving; // [esp+60h] [ebp-30h]
  unsigned int table_view; // [esp+74h] [ebp-1Ch]
  int expected_key; // [esp+88h] [ebp-8h]
  int key_shift; // [esp+8Ch] [ebp-4h]

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift(operand, first_sum, second_sum, &row, 1, chosen);
  table_view = table;
  *second_sum += *((_DWORD *)row + 15) + *(_DWORD *)(table + 60) * *((_DWORD *)row + 5);
  *first_sum += (unsigned int)(*(_DWORD *)(table_view + 60) * *((_DWORD *)row + 6)) >> 1;
  result = table;
  if ( *(_DWORD *)(table + 60) )
  {
    expected_key = 0;
    saving = 0;
    first_iterator = make_chunk_iterator(&initial_storage, table, 0);
    current.index00 = first_iterator->index00;
    current.chunk04 = first_iterator->chunk04;
    current.relative08 = first_iterator->relative08;
    current.owner0c = first_iterator->owner0c;
    while ( *(_DWORD *)(table + 60) - 1 > current.index00 )
    {
      saved.index00 = current.index00;
      saved.chunk04 = current.chunk04;
      saved.relative08 = current.relative08;
      saved.owner0c = current.owner0c;
      while ( *(_DWORD *)(table + 60) - 1 > current.index00 )
      {
        lookahead_iterator = next_chunk_iterator(&lookahead_storage, &current);
        next.index00 = lookahead_iterator->index00;
        next.chunk04 = lookahead_iterator->chunk04;
        next.relative08 = lookahead_iterator->relative08;
        next.owner0c = lookahead_iterator->owner0c;
        next_key = chunk_entry_first(&next);
        current_key = chunk_entry_first(&current);
        stepped = next_key - current_key == 1 << key_shift;
        if ( next_key - current_key != 1 << key_shift )
          break;
        current_target = chunk_entry_second(&current);
        next_target = chunk_entry_second(&next);
        same_target = next_target == current_target;
        if ( next_target != current_target )
          break;
        current.index00 = next.index00;
        current.chunk04 = next.chunk04;
        current.relative08 = next.relative08;
        current.owner0c = next.owner0c;
      }
      if ( current.index00 - saved.index00 + 1 <= 2 )
      {
        current.index00 = saved.index00;
        current.chunk04 = saved.chunk04;
        current.relative08 = saved.relative08;
        current.owner0c = saved.owner0c;
        first_key = chunk_entry_first(&current);
        if ( first_key >> key_shift == expected_key )
          ++expected_key;
      }
      else
      {
        *second_sum -= *((_DWORD *)row + 5) * (current.index00 - saved.index00 - 1);
        saving += *((_DWORD *)row + 6) * (current.index00 - saved.index00 - 1);
        saved_key = chunk_entry_first(&saved);
        if ( saved_key >> key_shift == expected_key )
        {
          *second_sum -= *((_DWORD *)row + 5);
          saving += *((_DWORD *)row + 6);
        }
        last_key = chunk_entry_first(&current);
        expected_key = (last_key >> key_shift) + 1;
      }
      following_iterator = next_chunk_iterator(&advance_storage, &current);
      current.index00 = following_iterator->index00;
      current.chunk04 = following_iterator->chunk04;
      current.relative08 = following_iterator->relative08;
      current.owner0c = following_iterator->owner0c;
    }
    result = saving >> 1;
    *first_sum -= saving >> 1;
  }
  return result;
}
