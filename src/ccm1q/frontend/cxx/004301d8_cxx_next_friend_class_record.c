/* 004301d8 cxx_next_friend_class_record (READ: IDA. Scans nominal records for class i, advancing across nested declaration and formal-parameter groups.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
SdsNominalRecordCandidate *__cdecl cxx_next_friend_class_record(SdsNominalRecordCandidate *record_scan) __asm__("FUN_004301d8");

SdsNominalRecordCandidate *__cdecl cxx_next_friend_class_record(SdsNominalRecordCandidate *record_scan)
{
next_record:
  while ( 2 )
  {
    record_scan = record_scan->next;
    if ( !record_scan )
      return nullptr;
    switch ( record_scan->record_class_14 )
    {
      case 'i':
        return record_scan;
      case 'r':
        while ( (*next_parameter_record(&record_scan, &record_scan))->record_class_14 != 115 )
          ;
        continue;
      case 't':
      case 'v':
      case 'x':
        if ( (record_scan->flags_08 & 0x4000) != 0 )
          continue;
        break;
      case 'u':
      case 'w':
        return nullptr;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_member_record(&record_scan, &record_scan);
    if ( !record_scan )
      return nullptr;
    if ( record_scan->record_class_14 != 98 )
      goto next_record;
  }
}
