/* 0043ce36 cxx_find_class_destructor (READ: IDA. When class flag 0x400 is set, searches initial member declarations for a function with flags_06 bit 3. 0041c061 sets that bit for a destructor.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");

SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record)
{
  SdsNominalRecordCandidate *member_scan;

  if ( (class_record->flags_08 & 0x400) == 0 )
    return nullptr;
  member_scan = class_record;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class_14 != 'b' )
      break;
    if ( header_is_function(&member_scan->type_header_18) && (member_scan->flags_06 & 8) != 0 )
      return member_scan;
  }
  return nullptr;
}
