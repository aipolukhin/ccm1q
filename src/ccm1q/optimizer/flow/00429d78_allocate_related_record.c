/* 00429d78 allocate_related_record (READ: bufd_ptrs record of 24 bytes, index -1, status 1) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b54 __asm__("DAT_004a2b54");
SdsSourceRelatedRecordCandidate **__cdecl allocate_related_record(SdsSourceRelatedRecordCandidate **output) __asm__("FUN_00429d78");

SdsSourceRelatedRecordCandidate **__cdecl allocate_related_record(SdsSourceRelatedRecordCandidate **output)
{
  *output = (SdsSourceRelatedRecordCandidate *)bufd_ptrs(ccm1q_ref_004a2b54, 24);
  (*output)->record_index_04 = -1;
  (*output)->status_14 = 1;
  return output;
}
