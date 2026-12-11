/* 0044949d block_ordinal (READ: a block's ordinal or the next with the block appended to DAT_004b85f0) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_too_many_blocks[] __asm__("s_too_many_blocks_004a721c");
extern int block_ordinal_count __asm__("DAT_004bd65c");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern _DWORD ccm1q_ref_004b85f0[2] __asm__("DAT_004b85f0");
int __cdecl block_ordinal(int block) __asm__("FUN_0044949d");

int __cdecl block_ordinal(int block)
{
  if ( *(_DWORD *)(block + 60) != -1 )
    return *(_DWORD *)(block + 60);
  if ( (unsigned int)(block_ordinal_count + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_blocks);
  append_index_entry(ccm1q_ref_004b85f0, block);
  return block_ordinal_count++;
}
