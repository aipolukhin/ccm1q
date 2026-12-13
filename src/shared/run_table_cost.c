#include "compiler_abi.h"
#include "switch_strategy.h"


extern int __cdecl choose_narrow_shift(int, unsigned int *, unsigned int *, unsigned char **, int, int *);
unsigned int __cdecl run_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen);

unsigned int __cdecl run_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
{
  SdsSwitchCaseIterator current;
  SdsSwitchCaseIterator next;
  SdsSwitchCaseIterator saved;
  SdsSwitchCaseIterator advance_storage;
  SdsSwitchCaseIterator lookahead_storage;
  SdsSwitchCaseIterator initial_storage;
  unsigned int result;
  SdsSwitchCaseIterator *first_iterator;
  SdsSwitchCaseIterator *lookahead_iterator;
  int next_key;
  int current_key;
  unsigned int saved_key;
  unsigned int last_key;
  unsigned int first_key;
  SdsSwitchCaseIterator *following_iterator;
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
    current = *first_iterator;
    while ( *(unsigned int *)(table + 60) - 1 > current.case_index )
    {
      saved = current;
      while ( *(unsigned int *)(table + 60) - 1 > current.case_index )
      {
        lookahead_iterator = next_chunk_iterator(&lookahead_storage, &current);
        next = *lookahead_iterator;
        next_key = switch_case_value(&next);
        current_key = switch_case_value(&current);
        if ( next_key - current_key != 1 << key_shift )
          break;
        current_target = switch_case_target(&current);
        next_target = switch_case_target(&next);
        if ( next_target != current_target )
          break;
        current = next;
      }
      if ( current.case_index - saved.case_index + 1 <= 2 )
      {
        current = saved;
        first_key = switch_case_value(&current);
        if ( first_key >> key_shift == expected_key )
          ++expected_key;
      }
      else
      {
        *second_sum -= *((unsigned int *)row + 5) * (current.case_index - saved.case_index - 1);
        saving += *((unsigned int *)row + 6) * (current.case_index - saved.case_index - 1);
        saved_key = switch_case_value(&saved);
        if ( saved_key >> key_shift == expected_key )
        {
          *second_sum -= *((unsigned int *)row + 5);
          saving += *((unsigned int *)row + 6);
        }
        last_key = switch_case_value(&current);
        expected_key = (last_key >> key_shift) + 1;
      }
      following_iterator = next_chunk_iterator(&advance_storage, &current);
      current = *following_iterator;
    }
    result = saving >> 1;
    *first_sum -= saving >> 1;
  }
  return result;
}
