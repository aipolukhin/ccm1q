#include "compiler_abi.h"
#include "options_file.h"
extern int (__cdecl *reaching_definitions_block_filter)(int);
extern int __cdecl block_in_reaching_definitions_sweep(int);
extern int ccm1q_ref_current_flow_block_address_storage;
extern int ccm1q_ref_active_loop_membership_address_storage;
extern unsigned int __cdecl rd_solve();
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern unsigned int __cdecl records_forward(SdsSourceFlowBlock *block);
extern unsigned int __cdecl ccm1q_ref_dump_reaching_definitions_actions(SdsSourceFlowBlock *);
int __cdecl rd_solve_loop(int filter_record, int filter_block);

int __cdecl rd_solve_loop(int filter_record, int filter_block)
{
  int result;
  SdsSourceFlowBlock *block;

  reaching_definitions_block_filter = block_in_reaching_definitions_sweep;
  ccm1q_ref_current_flow_block_address_storage = filter_block;
  ccm1q_ref_active_loop_membership_address_storage = filter_record;
  rd_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
  {
    if ( block_in_reaching_definitions_sweep((int)block) )
      records_forward(block);
  }
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
    return ccm1q_ref_dump_reaching_definitions_actions(ccm1q_flow_tail);
  return result;
}
