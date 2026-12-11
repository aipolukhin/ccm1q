/* 0048f170 free_virtual_space (READ: a virtual space's buffers, descriptors and pointer table released (release_counted_block), then the space) */
#include "ccm1q_raw.h"
extern void __cdecl release_counted_block(int a1, void *Block, int a3) __asm__("FUN_0048eced");
extern char str_buffers[] __asm__("s_buffers_004b5470");
extern char str_buf_descrs[] __asm__("s_buf_descrs_004b5478");
extern char str_buf_descr_ptrs[] __asm__("s_buf_descr_ptrs_004b5484");
extern char str_virtual_space_004b5494[] __asm__("s_virtual_space_004b5494");
void __cdecl free_virtual_space(unsigned __int16 *Block) __asm__("FUN_0048f170");

void __cdecl free_virtual_space(unsigned __int16 *Block)
{
  int i; // [esp+Ch] [ebp-4h]

  if ( Block )
  {
    if ( *((_DWORD *)Block + 8) )
    {
      for ( i = Block[8] - 1; i >= 0; --i )
      {
        release_counted_block(
          (int)str_buffers,
          **(void ***)(*((_DWORD *)Block + 8) + 4 * i),
          Block[6] * *((unsigned __int8 *)Block + 8));
        release_counted_block((int)str_buf_descrs, *(void **)(*((_DWORD *)Block + 8) + 4 * i), 4 * *((unsigned __int8 *)Block + 8));
      }
      release_counted_block((int)str_buf_descr_ptrs, *((void **)Block + 8), 4 * Block[5]);
    }
    release_counted_block((int)str_virtual_space_004b5494, Block, 40);
  }
}
