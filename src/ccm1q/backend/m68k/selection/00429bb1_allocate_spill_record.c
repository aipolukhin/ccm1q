/* 00429bb1 allocate_spill_record (READ: bufd_ptrs of 24 bytes (a spill record)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
SdsSpillBookkeepingCandidate **__cdecl allocate_spill_record(SdsSpillBookkeepingCandidate **output) __asm__("FUN_00429bb1");

SdsSpillBookkeepingCandidate **__cdecl allocate_spill_record(SdsSpillBookkeepingCandidate **output)
{
  *output = (SdsSpillBookkeepingCandidate *)bufd_ptrs(ccm1q_ref_004a2b30, 24);
  return output;
}
