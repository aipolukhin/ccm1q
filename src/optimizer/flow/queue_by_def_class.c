#include "compiler_abi.h"
#include "flow_lists.h"

extern SdsInvariantQueue loop_definitions_worklist;
extern SdsInvariantQueue invariant_candidate_list;

int queue_by_def_class(SdsInvariantWorkItem *item)
{
  switch ( classify_invariant_statement(&item->statement, item->statement.first_use) )
  {
    case SDS_INVARIANT_WAITING:
      append_invariant_work(&loop_definitions_worklist, item);
      item->state = SDS_INVARIANT_WAITING;
      break;
    case SDS_INVARIANT_CANDIDATE:
      append_invariant_work(&invariant_candidate_list, item);
      item->state = SDS_INVARIANT_CANDIDATE;
      return 1;
    case SDS_INVARIANT_FIXED:
      item->state = SDS_INVARIANT_FIXED;
      break;
    default:
      break;
  }
  return 0;
}
