#include "compiler_abi.h"
#include "options_file.h"

extern int (*reaching_definitions_block_filter)(int);
int block_in_reaching_definitions_sweep(int);
extern int current_flow_block;
extern int active_loop_record;
unsigned int rd_solve(void);
extern SdsSourceFlowBlock *ccm1q_flow_tail;
unsigned int records_forward(SdsSourceFlowBlock *block);
unsigned int dump_reaching_definitions_actions(SdsSourceFlowBlock *);
int rd_solve_loop(int filter_record, int filter_block)
{
  int result;
  SdsSourceFlowBlock *block;

  reaching_definitions_block_filter = block_in_reaching_definitions_sweep;
  current_flow_block = filter_block;
  active_loop_record = filter_record;
  rd_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
  {
    if ( block_in_reaching_definitions_sweep((int)block) )
      records_forward(block);
  }
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
    return dump_reaching_definitions_actions(ccm1q_flow_tail);
  return result;
}
