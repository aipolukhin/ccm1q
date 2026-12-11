/* 0041dff3 cxx_subobjects_can_copy_const (READ: IDA. Checks base and aggregate member types for a copy operation that accepts a const source.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern _DWORD __cdecl cxx_type_can_copy_const(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_0041e6c2");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
int __cdecl cxx_subobjects_can_copy_const(SdsNominalRecordCandidate *class_record, int assignment_operation) __asm__("FUN_0041dff3");

int __cdecl cxx_subobjects_can_copy_const(SdsNominalRecordCandidate *class_record, int assignment_operation)
{
  SdsNominalRecordCandidate *record;

  record = class_record;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( !cxx_type_can_copy_const(&record->type_header_18, assignment_operation) )
      return 0;
  }
  record = class_record;
  while ( 1 )
  {
    next_member_record(&record, &record);
    if ( !record || record->record_class_14 != 98 )
      break;
    if ( (record->flags_08 & 0x2002000) == 0
      && is_struct_or_union_type(&record->type_header_18)
      && !cxx_type_can_copy_const(&record->type_header_18, assignment_operation) )
    {
      return 0;
    }
  }
  return 1;
}
