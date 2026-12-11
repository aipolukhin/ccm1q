/* 0041d94f first_constructor_record (READ: the first member record (class 98) of a descriptor with flag 0x400 (has constructors) that is a function with flag 4 (a constructor); none: NULL. A C struct has no 0x400. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");

SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor)
{
  SdsNominalRecordCandidate *member; // [esp+10h] [ebp-8h]
  SdsNominalRecordCandidate *cursor; // [esp+14h] [ebp-4h] BYREF

  if ( (descriptor->flags_08 & 0x400) == 0 )
    return nullptr;
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class_14 != 98 )
      break;
    if ( header_is_function(&cursor->type_header_18) && (member->flags_06 & 4) != 0 )
      return cursor;
  }
  return nullptr;
}
