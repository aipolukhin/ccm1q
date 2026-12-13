#include "compiler_abi.h"
#include "switch_strategy.h"
#include "switch_cost.h"

unsigned int run_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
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
  const SdsSourceFlowBlock *next_target;
  const SdsSourceFlowBlock *current_target;
  const SdsSwitchCostRow *cost;
  unsigned int saving;
  int expected_key;
  int key_shift;

  const SdsSourceBranchTable *cases = (const SdsSourceBranchTable *)table;

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift((SdsSourceFlowBlock *)operand, first_sum, second_sum, &cost, 1,
                                 (SdsSwitchNarrowing *)chosen);
  *second_sum += cost->run_setup_space + cases->sorted_case_count * cost->key.space;
  *first_sum += (unsigned int)(cases->sorted_case_count * cost->key.time) >> 1;
  result = table;
  if ( cases->sorted_case_count )
  {
    expected_key = 0;
    saving = 0;
    first_iterator = make_chunk_iterator(&initial_storage, cases, 0);
    current = *first_iterator;
    while ( cases->sorted_case_count - 1 > current.case_index )
    {
      saved = current;
      while ( cases->sorted_case_count - 1 > current.case_index )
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
        *second_sum -= cost->key.space * (current.case_index - saved.case_index - 1);
        saving += cost->key.time * (current.case_index - saved.case_index - 1);
        saved_key = switch_case_value(&saved);
        if ( saved_key >> key_shift == expected_key )
        {
          *second_sum -= cost->key.space;
          saving += cost->key.time;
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
