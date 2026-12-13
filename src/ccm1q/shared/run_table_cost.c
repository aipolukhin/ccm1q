#include "compiler_abi.h"

/* A table-cost iterator occupies four words. */
 typedef struct ccm_iterator16 { unsigned int index00; unsigned int chunk04; unsigned int relative08; unsigned int owner0c; } ccm_iterator16;
 typedef char iterator_size16[(sizeof(ccm_iterator16)==16)?1:-1];

extern int __cdecl choose_narrow_shift(int, unsigned int *, unsigned int *, unsigned char **, int, int *);
extern ccm_iterator16 *__cdecl make_chunk_iterator(ccm_iterator16 *,unsigned int,unsigned int);
extern ccm_iterator16 *__cdecl next_chunk_iterator(ccm_iterator16 *,const ccm_iterator16 *);
extern int __cdecl chunk_entry_first(const ccm_iterator16 *);
extern int __cdecl chunk_entry_second(const ccm_iterator16 *);
unsigned int __cdecl run_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen);

unsigned int __cdecl run_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
{
  ccm_iterator16 current;
  ccm_iterator16 next;
  ccm_iterator16 saved;
  ccm_iterator16 advance_storage;
  ccm_iterator16 lookahead_storage;
  ccm_iterator16 initial_storage;
  unsigned int result;
  ccm_iterator16 *first_iterator;
  ccm_iterator16 *lookahead_iterator;
  int next_key;
  int current_key;
  unsigned int saved_key;
  unsigned int last_key;
  unsigned int first_key;
  ccm_iterator16 *following_iterator;
  int same_target;
  int stepped;
  int next_target;
  int current_target;
  unsigned char *row;
  unsigned int saving;
  unsigned int table_view;
  int expected_key;
  int key_shift;

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift(operand, first_sum, second_sum, &row, 1, chosen);
  table_view = table;
  *second_sum += *((unsigned int *)row + 15) + *(unsigned int *)(table + 60) * *((unsigned int *)row + 5);
  *first_sum += (unsigned int)(*(unsigned int *)(table_view + 60) * *((unsigned int *)row + 6)) >> 1;
  result = table;
  if ( *(unsigned int *)(table + 60) )
  {
    expected_key = 0;
    saving = 0;
    first_iterator = make_chunk_iterator(&initial_storage, table, 0);
    current.index00 = first_iterator->index00;
    current.chunk04 = first_iterator->chunk04;
    current.relative08 = first_iterator->relative08;
    current.owner0c = first_iterator->owner0c;
    while ( *(unsigned int *)(table + 60) - 1 > current.index00 )
    {
      saved.index00 = current.index00;
      saved.chunk04 = current.chunk04;
      saved.relative08 = current.relative08;
      saved.owner0c = current.owner0c;
      while ( *(unsigned int *)(table + 60) - 1 > current.index00 )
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
        *second_sum -= *((unsigned int *)row + 5) * (current.index00 - saved.index00 - 1);
        saving += *((unsigned int *)row + 6) * (current.index00 - saved.index00 - 1);
        saved_key = chunk_entry_first(&saved);
        if ( saved_key >> key_shift == expected_key )
        {
          *second_sum -= *((unsigned int *)row + 5);
          saving += *((unsigned int *)row + 6);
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
