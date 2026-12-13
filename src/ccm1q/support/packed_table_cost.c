#include "compiler_abi.h"

/* A table-cost iterator occupies four words. */
 typedef struct ccm_iterator16 { unsigned int index00; unsigned int chunk04; unsigned int relative08; unsigned int owner0c; } ccm_iterator16;
 typedef char iterator_size16[(sizeof(ccm_iterator16)==16)?1:-1];

extern int __cdecl choose_narrow_shift(int, unsigned int *, unsigned int *, unsigned char **, int, int *);
extern ccm_iterator16 *__cdecl make_chunk_iterator(ccm_iterator16 *,unsigned int,unsigned int);
extern ccm_iterator16 *__cdecl next_chunk_iterator(ccm_iterator16 *,const ccm_iterator16 *);
extern int __cdecl chunk_entry_first(const ccm_iterator16 *);
extern int __cdecl chunk_entry_second(const ccm_iterator16 *);
extern int *__cdecl power_of_two(int);
unsigned int *__cdecl packed_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen);

unsigned int *__cdecl packed_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
{
  ccm_iterator16 current;
  ccm_iterator16 next;
  ccm_iterator16 advance_storage;
  ccm_iterator16 initial_storage;
  ccm_iterator16 *first_iterator;
  ccm_iterator16 *following_iterator;
  int next_key;
  int current_key;
  int *entry_count_power;
  unsigned int *result;
  unsigned int entries;
  unsigned char *row;
  unsigned int walk_index;
  int key_shift;
  unsigned int entries_left;
  int next_target;
  int current_target;

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift(operand, first_sum, second_sum, &row, 1, chosen);
  entries_left = *(unsigned int *)(table + 60);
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
  *second_sum += *((unsigned int *)row + 17) + *((unsigned int *)row + 5) * ((3 * entries_left) >> 1);
  entry_count_power = power_of_two(entries_left);
  *first_sum += *((unsigned int *)row + 6) * entry_count_power[3];
  result = first_sum;
  if ( !*first_sum )
  {
    result = *((unsigned int **)row + 20);
    *first_sum = (unsigned int)(void *)result;
  }
  return result;
}
