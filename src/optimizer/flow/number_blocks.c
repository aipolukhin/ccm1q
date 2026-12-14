#include "compiler_abi.h"
#include "ir_action_codes.h"

void mark_reachable(unsigned int *);
unsigned int *number_blocks(unsigned int *first_block)
{
  unsigned int *result;
  unsigned int *block;
  unsigned int *labelled_block;
  int ordinal;

  ordinal = 0;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    block[14] = ordinal++;
    ((SdsSourceFlowBlock *)block)->flags &= ~(SDS_BLOCK_REACHABLE | SDS_BLOCK_PRESERVED_REACHABILITY_ROOT);
  }
  mark_reachable(first_block);
  result = first_block;
  for ( labelled_block = first_block; labelled_block; labelled_block = (unsigned int *)*labelled_block )
  {
    if ( (((const SdsSourceFlowBlock *)labelled_block)->flags & SDS_BLOCK_PRESERVE_ENTRY) != 0 )
    {
      ((SdsSourceFlowBlock *)labelled_block)->flags |= SDS_BLOCK_PRESERVED_REACHABILITY_ROOT;
      mark_reachable(labelled_block);
    }
    result = (unsigned int *)*labelled_block;
  }
  return result;
}
