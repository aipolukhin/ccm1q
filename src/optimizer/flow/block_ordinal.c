#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_too_many_blocks[];
extern int block_ordinal_count;
extern int __cdecl append_index_entry(unsigned int *, int);
extern unsigned int ccm1q_ref_block_handle_chunks[2];
int __cdecl block_ordinal(int block);

int __cdecl block_ordinal(int block)
{
  if ( *(unsigned int *)(block + 60) != -1 )
    return *(unsigned int *)(block + 60);
  if ( (unsigned int)(block_ordinal_count + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_blocks);
  append_index_entry(ccm1q_ref_block_handle_chunks, block);
  return block_ordinal_count++;
}
