#include "compiler_abi.h"
#include "flow_lists.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;

int *allocate_item(int *output_slot)
{
  SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)bufd_ptrs(action_part_pool, sizeof(*item));
  SdsSourceStatement *statement = &item->statement;
  *output_slot = (int)item;

  statement->statement_index = (unsigned int)-1;
  statement->owner_block = 0;
  statement->reaching_definitions_in = 0;
  statement->reaching_definitions_out = 0;
  statement->generated_definitions = 0;
  statement->killed_definitions = 0;
  statement->live_in = 0;
  statement->live_out = 0;
  statement->live_gen = 0;
  statement->live_kill = 0;
  statement->first_use = 0;
  item->next = 0;
  item->previous = 0;
  item->state = SDS_INVARIANT_UNCLASSIFIED;
  return output_slot;
}
