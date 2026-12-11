/* 0041e38d cxx_class_requires_copy_assignment (READ: IDA. Tests a class for a virtual base, virtual table pointer or subobject with nontrivial copy assignment.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeaderCandidate *) __asm__("FUN_0041ddeb");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
int __cdecl cxx_class_requires_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041e38d");

int __cdecl cxx_class_requires_copy_assignment(SdsNominalRecordCandidate *descriptor)
{
  SdsNominalRecordCandidate *record;

  if ( cxx_has_virtual_base(descriptor) || cxx_find_vtable_pointer(descriptor) )
    return 1;
  record = descriptor;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( cxx_subobject_requires_copy_assignment(&record->type_header_18) )
      return 1;
  }
  record = descriptor;
  while ( 1 )
  {
    next_member_record(&record, &record);
    if ( !record || record->record_class_14 != 98 )
      break;
    if ( (record->flags_08 & 0x2002000) == 0 && cxx_subobject_requires_copy_assignment(&record->type_header_18) )
      return 1;
  }
  return 0;
}
