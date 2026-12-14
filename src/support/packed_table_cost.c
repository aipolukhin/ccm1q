#include "compiler_abi.h"
#include "host_scalar_types.h"
#include "switch_strategy.h"
#include "switch_cost.h"

unsigned int *packed_table_cost(unsigned int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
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
  unsigned int *result;
  unsigned int entries;
  const SdsSwitchCostRow *cost;
  unsigned int walk_index;
  int key_shift;
  unsigned int entries_left;
  const SdsSourceFlowBlock *next_target;
  const SdsSourceFlowBlock *current_target;

  const SdsSourceBranchTable *cases = (const SdsSourceBranchTable *)table;

  *second_sum = 0;
  *first_sum = 0;
  key_shift = choose_narrow_shift((SdsSourceFlowBlock *)operand, first_sum, second_sum, &cost, 1,
                                 (SdsSwitchNarrowing *)chosen);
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
  *second_sum += cost->binary_setup_space + cost->key.space * ((3 * entries_left) >> 1);
  entry_count_power = power_of_two(entries_left);
  *first_sum += cost->key.time * entry_count_power->exponent;
  result = first_sum;
  if ( !*first_sum )
  {
    result = (unsigned int *)cost->binary_empty_time;
    *first_sum = (unsigned int)(void *)result;
  }
  return result;
}
