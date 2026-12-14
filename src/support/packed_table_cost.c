#include "compiler_abi.h"
#include "host_scalar_types.h"
#include "switch_strategy.h"

void packed_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan)
{
  SdsSwitchCaseIterator current;
  SdsSwitchCaseIterator next;
  SdsSwitchCaseIterator advance_storage;
  SdsSwitchCaseIterator initial_storage;
  SdsSwitchCaseIterator *first_iterator;
  SdsSwitchCaseIterator *following_iterator;
  int next_key;
  int current_key;
  const SdsPowerOfTwo *entry_count_power;
  unsigned int entries;
  const SdsSwitchCostRow *cost;
  unsigned int walk_index;
  int key_shift;
  unsigned int entries_left;
  const SdsSourceFlowBlock *next_target;
  const SdsSourceFlowBlock *current_target;


  *space = 0;
  *time = 0;
  key_shift = choose_narrow_shift(block, time, space, &cost, 1,
                                 plan);
  entries_left = cases->sorted_case_count;
  entries = entries_left;
  walk_index = 0;
  if ( entries_left )
  {
    first_iterator = make_chunk_iterator(&initial_storage, cases, 0);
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
  *space += cost->binary_setup_space + cost->key.space * ((3 * entries_left) >> 1);
  entry_count_power = power_of_two(entries_left);
  *time += cost->key.time * entry_count_power->exponent;
  if (!*time)
    *time = cost->binary_empty_time;
}
