#include "compiler_abi.h"
extern int new_block();
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_beg[];
extern int current_block;
int bb_beg();

int bb_beg()
{
  unsigned int *successor_block;

  if ( (*(unsigned char *)(current_block + 4) & 8) != 0 )
  {
    successor_block = (unsigned int *)new_block();
    switch ( *(unsigned char *)(current_block + 36) )
    {
      case 0:
        ccm_template_error(str_bb_beg);
        break;
      case 1:
      case 3:
        successor_block[1] = 2;
        break;
      default:
        break;
    }
    *successor_block = *(unsigned int *)current_block;
    *(unsigned int *)current_block = successor_block;
    current_block = (int)successor_block;
  }
  return current_block;
}
