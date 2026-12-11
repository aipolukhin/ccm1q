/* 00429d50 allocate_rewrite_use (READ: bufd_ptrs record of 40 bytes from DAT_004a2b54) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b54 __asm__("DAT_004a2b54");
SdsSourceRewriteUseCandidate **__cdecl allocate_rewrite_use(SdsSourceRewriteUseCandidate **output) __asm__("FUN_00429d50");

SdsSourceRewriteUseCandidate **__cdecl allocate_rewrite_use(SdsSourceRewriteUseCandidate **output)
{
  *output = (SdsSourceRewriteUseCandidate *)bufd_ptrs(ccm1q_ref_004a2b54, 40);
  return output;
}
