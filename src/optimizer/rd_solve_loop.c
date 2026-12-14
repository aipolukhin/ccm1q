#include "compiler_abi.h"
#include "flow_blocks.h"
#include "flow_lists.h"
#include "options_file.h"

extern SdsSourceFlowBlock *current_flow_block;
extern SdsLoopRecord *active_loop_record;
unsigned int rd_solve(void);
unsigned int records_forward(SdsSourceFlowBlock *block);
void rd_solve_loop(SdsLoopRecord *loop, SdsSourceFlowBlock *header)
{
  SdsSourceFlowBlock *block;

  reaching_definitions_block_filter = block_in_reaching_definitions_sweep;
  current_flow_block = header;
  active_loop_record = loop;
  rd_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
  {
    if ( block_in_reaching_definitions_sweep(block) )
      records_forward(block);
  }
  if ( compiler_options.dump_function_passes )
    dump_reaching_definitions_actions(ccm1q_flow_tail);
}
