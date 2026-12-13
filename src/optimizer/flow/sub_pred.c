#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_sub_pred[];
extern char str_sub_pred_not_found[];
void __cdecl sub_pred(int block_address, int predecessor_address);

void __cdecl sub_pred(int block_address, int predecessor_address)
{
  int entry_index;
  int *chunk;

  if ( block_address )
  {
    if ( !*(unsigned int *)(block_address + 96) )
      ccm_template_error(str_sub_pred);
    for ( chunk = *(int **)(block_address + 96); chunk; chunk = (int *)*chunk )
    {
      for ( entry_index = 0; *((unsigned short *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( predecessor_address == chunk[entry_index + 2] )
        {
          chunk[entry_index + 2] = chunk[(unsigned short)(*((unsigned short *)chunk + 2))-- + 1];
          return;
        }
      }
    }
    ccm_template_error(str_sub_pred_not_found);
  }
}
