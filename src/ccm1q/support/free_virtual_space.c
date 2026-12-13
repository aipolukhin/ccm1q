#include "compiler_abi.h"
extern void __cdecl release_counted_block(int, void *Block, int);
extern char str_buffers[];
extern char str_buf_descrs[];
extern char str_buf_descr_ptrs[];
extern char str_virtual_space_3[];
void __cdecl free_virtual_space(unsigned short *Block);

void __cdecl free_virtual_space(unsigned short *Block)
{
  int i;

  if ( Block )
  {
    if ( *((unsigned int *)Block + 8) )
    {
      for ( i = Block[8] - 1; i >= 0; --i )
      {
        release_counted_block(
          (int)str_buffers,
          **(void ***)(*((unsigned int *)Block + 8) + 4 * i),
          Block[6] * *((unsigned char *)Block + 8));
        release_counted_block((int)str_buf_descrs, *(void **)(*((unsigned int *)Block + 8) + 4 * i), 4 * *((unsigned char *)Block + 8));
      }
      release_counted_block((int)str_buf_descr_ptrs, *((void **)Block + 8), 4 * Block[5]);
    }
    release_counted_block((int)str_virtual_space_3, Block, 40);
  }
}
