#include "compiler_abi.h"
#include "options_file.h"
extern int (__cdecl *reaching_definitions_block_filter)(unsigned int);
extern unsigned int __cdecl rd_solve();
extern unsigned int __cdecl records_forward(SdsSourceFlowBlock *block);
extern unsigned int __cdecl ccm1q_ref_dump_reaching_definitions_actions(SdsSourceFlowBlock *);
unsigned int __cdecl rd_propagate(SdsSourceFlowBlock *first_block);

unsigned int __cdecl rd_propagate(SdsSourceFlowBlock *first_block)
{
  unsigned int result;
  SdsSourceFlowBlock *block;

  reaching_definitions_block_filter = 0;
  rd_solve();
  for ( block = first_block; block; block = block->next )
    records_forward(block);
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
    return ccm1q_ref_dump_reaching_definitions_actions(first_block);
  return result;
}
