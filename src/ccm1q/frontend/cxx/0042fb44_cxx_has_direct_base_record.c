/* 0042fb44 cxx_has_direct_base_record (READ: IDA. Checks for the same base record in the immediate base list.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
int __cdecl cxx_has_direct_base_record(SdsNominalRecordCandidate *target_base, SdsNominalRecordCandidate *base_scan) __asm__("FUN_0042fb44");

int __cdecl cxx_has_direct_base_record(SdsNominalRecordCandidate *target_base, SdsNominalRecordCandidate *base_scan)
{
  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      break;
    if ( base_scan == target_base )
      return 1;
  }
  return 0;
}
