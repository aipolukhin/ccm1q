#include "compiler_abi.h"

unsigned int action_event_index(int);
int assign_indexed_action_indexes(void *first_block)
{
  int result;
  SdsSourceFlowBlock *block;

  result = (int)first_block;
  for ( block = first_block; block; block = block->next )
  {
    for ( SdsSourceStatement *statement = block->first_statement; statement; statement = statement->next )
      statement->statement_index = action_event_index((int)statement);
    result = (int)block->next;
  }
  return result;
}
