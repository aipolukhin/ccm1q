#include "compiler_abi.h"
extern int __cdecl block_ends_in_jump(int destination_block);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_aire[];
extern SdsAction *__cdecl add_label_action_at_head(int destination_block, unsigned int source_block);
int __cdecl bb_aire(int destination_block, int source_block);

int __cdecl bb_aire(int destination_block, int source_block)
{
  int result;
  unsigned int *i;

  result = block_ends_in_jump(source_block);
  if ( result )
  {
    result = source_block;
    if ( *(unsigned int *)(source_block + 44) )
    {
      if ( !destination_block )
        ccm_template_error(str_bb_aire);
      for ( i = *(unsigned int **)(source_block + 44); i; i = (unsigned int *)*i )
        add_label_action_at_head(destination_block, i[1]);
      *(unsigned int *)(source_block + 44) = 0;
      return source_block;
    }
  }
  return result;
}
