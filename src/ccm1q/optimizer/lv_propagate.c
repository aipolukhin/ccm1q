#include "compiler_abi.h"
#include "options_file.h"
extern int (__cdecl *liveness_block_filter)(unsigned int);
extern int __cdecl lv_solve();
extern unsigned int __cdecl live_out_backward(SdsSourceFlowBlock *block);
extern unsigned int __cdecl ccm1q_ref_dump_live_variables_actions(SdsSourceFlowBlock *);
int __cdecl lv_propagate(SdsSourceFlowBlock *first_block);

int __cdecl lv_propagate(SdsSourceFlowBlock *first_block)
{
  int result;
  SdsSourceFlowBlock *block;

  liveness_block_filter = 0;
  lv_solve();
  for ( block = first_block; block; block = block->next )
    live_out_backward(block);
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
    return ccm1q_ref_dump_live_variables_actions(first_block);
  return result;
}
