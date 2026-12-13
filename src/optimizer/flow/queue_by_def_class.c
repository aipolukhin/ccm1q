#include "compiler_abi.h"
#include "flow_lists.h"

unsigned int uses_def_class(int, unsigned int);
int append_block_list(unsigned int *, int);
extern SdsFlowList loop_definitions_worklist;
extern SdsFlowList invariant_candidate_list;

int queue_by_def_class(SdsInvariantWorkItem *item)
{
  switch ( uses_def_class((int)item, (unsigned int)item->statement.first_use) )
  {
    case SDS_INVARIANT_WAITING:
      append_block_list((unsigned int *)&loop_definitions_worklist, (int)item);
      item->state = SDS_INVARIANT_WAITING;
      break;
    case SDS_INVARIANT_CANDIDATE:
      append_block_list((unsigned int *)&invariant_candidate_list, (int)item);
      item->state = SDS_INVARIANT_CANDIDATE;
      return 1;
    case SDS_INVARIANT_FIXED:
      item->state = SDS_INVARIANT_FIXED;
      break;
  }
  return 0;
}
