/* 0041f039 cxx_needs_virtual_base_offset_slot (READ: IDA. The sole caller tests whether it must add a :vboa record. This version returns zero in EAX without reading the argument.) */
#include "ccm1q_raw.h"
int __cdecl cxx_needs_virtual_base_offset_slot(const SdsNominalRecordCandidate *virtual_base_type) __asm__("FUN_0041f039");

int __cdecl cxx_needs_virtual_base_offset_slot(const SdsNominalRecordCandidate *virtual_base_type)
{
  /* The PE entry does not read the argument and clears EAX at 0041f03f. */
  (void)virtual_base_type;
  return 0;
}
