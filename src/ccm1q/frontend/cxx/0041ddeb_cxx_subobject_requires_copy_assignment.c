/* 0041ddeb cxx_subobject_requires_copy_assignment (READ: IDA. Checks an aggregate, its bases and its members for assignment that needs a synthesized class copy operation.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *cxx_user_assignment_operator __asm__("DAT_004bdca8");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeaderCandidate *declared_type) __asm__("FUN_0041ddeb");

int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeaderCandidate *declared_type)
{
  SdsTypeHeaderCandidate type_header;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *record;

  copy_words8((_DWORD *)&type_header, (const _DWORD *)declared_type);
  while ( ccm_derivation_kind(&type_header) == 3 )
    ccm_header_base_step(&type_header, &type_header);
  if ( is_struct_or_union_type(&type_header) )
  {
    descriptor = (SdsNominalRecordCandidate *)struct_descriptor(&type_header);
    cxx_user_assignment_operator = cxx_find_copy_assignment(descriptor);
    if ( cxx_user_assignment_operator )
      return 1;
    record = cxx_find_virtual_base_list(descriptor);
    if ( record )
      return 1;
    record = cxx_find_vtable_pointer(descriptor);
    if ( record )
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
  }
  return 0;
}
