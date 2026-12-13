#include "compiler_abi.h"
#include "flow_lists.h"

void mark_items_one(SdsSourceFlowBlock *block)
{
  for ( SdsSourceStatement *statement = block->first_statement; statement; statement = statement->next )
  {
    SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)statement;
    if ( item->state != SDS_INVARIANT_FIXED )
      item->state = SDS_INVARIANT_WAITING;
  }
}
