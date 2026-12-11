/* 00429bd9 allocate_block20 (READ: bufd_ptrs of 20 bytes) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
SdsReuseEntryCandidate **__cdecl allocate_block20(SdsReuseEntryCandidate **output) __asm__("FUN_00429bd9");

SdsReuseEntryCandidate **__cdecl allocate_block20(SdsReuseEntryCandidate **output)
{
  *output = (SdsReuseEntryCandidate *)bufd_ptrs(ccm1q_ref_004a2b30, sizeof(**output));
  return output;
}
