#include "compiler_abi.h"
#include "flow_lists.h"
#include "options_file.h"

void lv_solve(void);
unsigned int live_out_backward(SdsSourceFlowBlock *block);
void lv_propagate(SdsSourceFlowBlock *first_block)
{
  SdsSourceFlowBlock *block;

  liveness_block_filter = 0;
  lv_solve();
  for ( block = first_block; block; block = block->next )
    live_out_backward(block);
  if ( compiler_options.dump_function_passes )
    dump_live_variables_actions(first_block);
}
