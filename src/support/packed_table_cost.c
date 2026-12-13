#include "compiler_abi.h"
#include "switch_strategy.h"


extern int __cdecl choose_narrow_shift(int, unsigned int *, unsigned int *, unsigned char **, int, int *);
extern int *__cdecl power_of_two(int);
unsigned int *__cdecl packed_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen);

unsigned int *__cdecl packed_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
{
  SdsSwitchCaseIterator current;
  SdsSwitchCaseIterator next;
  SdsSwitchCaseIterator advance_storage;
  SdsSwitchCaseIterator initial_storage;
  SdsSwitchCaseIterator *first_iterator;
  SdsSwitchCaseIterator *following_iterator;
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
    current = *first_iterator;
  }
  while ( walk_index + 1 < entries )
  {
    following_iterator = next_chunk_iterator(&advance_storage, &current);
    next = *following_iterator;
    next_key = switch_case_value(&next);
    current_key = switch_case_value(&current);
    if ( next_key - current_key == 1 << key_shift )
    {
      current_target = switch_case_target(&current);
      next_target = switch_case_target(&next);
      if ( next_target == current_target && entries_left > 2 )
        --entries_left;
    }
    current = next;
    walk_index = next.case_index;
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
