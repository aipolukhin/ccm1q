#include "compiler_abi.h"
#include "flow_blocks.h"
#include "flow_lists.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_lv_solve_loop_pre_header[];
extern SdsSourceFlowBlock *liveness_sweep_header;
extern SdsLoopRecord *liveness_sweep_block_list;
void lv_solve(void);
unsigned int live_out_backward(SdsSourceFlowBlock *block);
void lv_solve_loop(SdsLoopRecord *loop, SdsSourceFlowBlock *header)
{
  SdsSourceFlowBlock *block;

  if ( compiler_options.dump_function_passes )
    lib_printf(str_lv_solve_loop_pre_header, header->dominator_index);
  liveness_block_filter = block_in_liveness_sweep;
  liveness_sweep_header = header;
  liveness_sweep_block_list = loop;
  lv_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
  {
    if ( block_in_liveness_sweep(block) )
      live_out_backward(block);
  }
  if ( compiler_options.dump_function_passes )
    dump_live_variables_actions(ccm1q_flow_tail);
}
