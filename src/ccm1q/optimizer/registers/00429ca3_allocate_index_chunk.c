/* 00429ca3 allocate_index_chunk (READ: bufd_ptrs chunk of 256 bytes from DAT_004a2b40; next 0, count 0) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b40 __asm__("DAT_004a2b40");
int *__cdecl allocate_index_chunk(int *result_slot) __asm__("FUN_00429ca3");

int *__cdecl allocate_index_chunk(int *result_slot)
{
  int chunk; // [esp+Ch] [ebp-4h]

  *result_slot = bufd_ptrs(ccm1q_ref_004a2b40, 256);
  chunk = *result_slot;
  *(_DWORD *)chunk = 0;
  *(_WORD *)(chunk + 4) = 0;
  return result_slot;
}
