#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_lv_solve_loop_pre_header[];
extern int (*liveness_block_filter)(int);
extern int block_in_liveness_sweep(int);
extern int liveness_sweep_header;
extern int liveness_sweep_block_list;
extern int lv_solve();
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern unsigned int live_out_backward(SdsSourceFlowBlock *block);
extern unsigned int ccm1q_ref_dump_live_variables_actions(SdsSourceFlowBlock *);
int lv_solve_loop(int filter_record, int filter_block)
{
  int result;
  SdsSourceFlowBlock *block;

  if ( compiler_options.dump_function_passes )
    lib_printf(str_lv_solve_loop_pre_header, *(unsigned int *)(filter_block + 60));
  liveness_block_filter = block_in_liveness_sweep;
  liveness_sweep_header = filter_block;
  liveness_sweep_block_list = filter_record;
  lv_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
  {
    if ( block_in_liveness_sweep((int)block) )
      live_out_backward(block);
  }
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
    return ccm1q_ref_dump_live_variables_actions(ccm1q_flow_tail);
  return result;
}
