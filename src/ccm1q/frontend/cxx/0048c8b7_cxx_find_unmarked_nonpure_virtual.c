/* 0048c8b7 cxx_find_unmarked_nonpure_virtual (READ: IDA. Finds the first virtual member that lacks both the pure flag and symbol flag 0x4000.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *class_record) __asm__("FUN_0048c8b7");

SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *class_record)
{
  SdsNominalRecordCandidate *cursor;

  if ( (class_record->flags_08 & 0x10) == 0 )
    return nullptr;
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    if ( cursor->record_class_14 != 'b' )
      break;
    if ( header_is_function(&cursor->type_header_18)
      && (*(_DWORD *)&cursor->flags_04 & 0x410000) == 0x10000
      && (cursor->flags_08 & 0x4000) == 0 )
    {
      return cursor;
    }
  }
  return nullptr;
}
