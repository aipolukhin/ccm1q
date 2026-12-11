/* 00429b89. Allocate 16 bytes from the saved token pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *saved_token_pool __asm__("DAT_004a2b34");
_DWORD *__cdecl allocate_block16(_DWORD *allocation_out) __asm__("FUN_00429b89");

_DWORD *__cdecl allocate_block16(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(saved_token_pool, 16);
  return allocation_out;
}
