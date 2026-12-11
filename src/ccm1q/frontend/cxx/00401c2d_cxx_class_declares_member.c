/* 00401c2d cxx_class_declares_member (READ: IDA. Matches a member by record identity within the initial member group of a class.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
int __cdecl cxx_class_declares_member(SdsNominalRecordCandidate *candidate_member, SdsNominalRecordCandidate *declaring_class) __asm__("FUN_00401c2d");

int __cdecl cxx_class_declares_member(SdsNominalRecordCandidate *candidate_member, SdsNominalRecordCandidate *declaring_class)
{
  SdsNominalRecordCandidate *member_scan;

  member_scan = declaring_class;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class_14 != 98 )
      break;
    if ( member_scan == candidate_member )
      return 1;
  }
  return 0;
}
