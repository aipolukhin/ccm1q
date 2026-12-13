#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_rpl_pred[];
extern char str_rpl_pred_not_found[];
void __cdecl rpl_pred(int block_address, int *old_predecessor, int *new_predecessor);

void __cdecl rpl_pred(int block_address, int *old_predecessor, int *new_predecessor)
{
  int entry_index;
  int **chunk;

  if ( block_address )
  {
    if ( !*(unsigned int *)(block_address + 96) )
      ccm_template_error(str_rpl_pred);
    for ( chunk = *(int ***)(block_address + 96); chunk; chunk = (int **)*chunk )
    {
      for ( entry_index = 0; *((unsigned short *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( old_predecessor == chunk[entry_index + 2] )
        {
          chunk[entry_index + 2] = new_predecessor;
          return;
        }
      }
    }
    ccm_template_error(str_rpl_pred_not_found);
  }
}
