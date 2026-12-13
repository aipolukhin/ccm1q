#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_is_mem_exit[];
extern char str_is_mem_exit_2[];
int __cdecl is_mem_exit(int block);

int __cdecl is_mem_exit(int block)
{
  int target_index;
  unsigned int *target_chunk;

  switch ( *(unsigned char *)(block + 36) )
  {
    case 0:
      ccm_template_error(str_is_mem_exit);
      return 0;
    case 1:
      if ( !*(unsigned int *)block )
      {
        ccm_template_error(str_is_mem_exit_2);
        return 0;
      }
      return (*(unsigned char *)(*(unsigned int *)block + 5) & 4) == 0;
    case 2:
    case 4:
    case 6:
    case 7:
      return (*(unsigned char *)(*(unsigned int *)(block + 40) + 5) & 4) == 0;
    case 3:
      return (*(unsigned char *)(*(unsigned int *)(block + 40) + 5) & 4) == 0
          || *(unsigned int *)block && (*(unsigned char *)(*(unsigned int *)block + 5) & 4) == 0;
    case 5:
      if ( (*(unsigned char *)(*(unsigned int *)(block + 40) + 5) & 4) == 0 )
        return 1;
      target_chunk = *(unsigned int **)(*(unsigned int *)(block + 52) + 4);
      break;
    default:
      return 0;
  }
  while ( target_chunk )
  {
    for ( target_index = 0; (signed int)target_chunk[1] > (signed int)target_index; ++target_index )
    {
      if ( (*(unsigned char *)(target_chunk[2 * target_index + 3] + 5) & 4) == 0 )
        return 1;
    }
    target_chunk = (unsigned int *)*target_chunk;
  }
  return 0;
}
