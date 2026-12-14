#include "compiler_abi.h"
#include "flow_lists.h"

void assign_indexed_action_indexes(SdsSourceFlowBlock *first_block)
{
  SdsSourceFlowBlock *block;

  for ( block = first_block; block; block = block->next )
  {
    for ( SdsSourceStatement *statement = block->first_statement; statement; statement = statement->next )
      statement->statement_index = action_event_index(statement);
  }
}
