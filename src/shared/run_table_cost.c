#include "compiler_abi.h"
#include "switch_strategy.h"

void run_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan)
{
  SdsSwitchCaseIterator current;
  SdsSwitchCaseIterator next;
  SdsSwitchCaseIterator saved;
  SdsSwitchCaseIterator advance_storage;
  SdsSwitchCaseIterator lookahead_storage;
  SdsSwitchCaseIterator initial_storage;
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


  *space = 0;
  *time = 0;
  key_shift = choose_narrow_shift(block, time, space, &cost, 1,
                                 plan);
  *space += cost->run_setup_space + cases->sorted_case_count * cost->key.space;
  *time += (unsigned int)(cases->sorted_case_count * cost->key.time) >> 1;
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
        *space -= cost->key.space * (current.case_index - saved.case_index - 1);
        saving += cost->key.time * (current.case_index - saved.case_index - 1);
        saved_key = switch_case_value(&saved);
        if ( saved_key >> key_shift == expected_key )
        {
          *space -= cost->key.space;
          saving += cost->key.time;
        }
        last_key = switch_case_value(&current);
        expected_key = (last_key >> key_shift) + 1;
      }
      following_iterator = next_chunk_iterator(&advance_storage, &current);
      current = *following_iterator;
    }
    *time -= saving >> 1;
  }
}
