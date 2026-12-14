#include "compiler_abi.h"
#include "flow_lists.h"
#include "options_file.h"

void rd_solve(void);
void rd_propagate(SdsSourceFlowBlock *first_block)
{
  SdsSourceFlowBlock *block;

  reaching_definitions_block_filter = 0;
  rd_solve();
  for ( block = first_block; block; block = block->next )
    records_forward(block);
  if ( compiler_options.dump_function_passes )
    dump_reaching_definitions_actions(first_block);
}
