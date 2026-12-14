#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_too_many_blocks[];
extern int block_ordinal_count;
int append_index_entry(unsigned int *, int);
extern unsigned int block_handle_chunks[2];
int block_ordinal(int block)
{
  const SdsSourceFlowBlock *source = (const SdsSourceFlowBlock *)block;
  if ( source->dominator_index != (unsigned int)-1 )
    return source->dominator_index;
  if ( (unsigned int)(block_ordinal_count + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_blocks);
  append_index_entry(block_handle_chunks, block);
  return block_ordinal_count++;
}
