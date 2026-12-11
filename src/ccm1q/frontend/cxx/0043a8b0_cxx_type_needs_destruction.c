/* 0043a8b0 cxx_type_needs_destruction (READ: IDA. Unwraps the input type and tests a class, its bases and non-static object members for a destructor. 00474afb uses this predicate before requesting declaration kind 2, the destructor branch of 0041c061.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *) __asm__("FUN_0043ce36");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");

int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type)
{
  int aggregate_kind;
  SdsTypeHeaderCandidate normalized_type;
  SdsNominalRecordCandidate *class_record;
  SdsNominalRecordCandidate *member_scan;

  copy_words8((_DWORD *)&normalized_type, (const _DWORD *)input_type);
  while ( ccm_derivation_kind(&normalized_type) == 3 )
    ccm_header_base_step(&normalized_type, &normalized_type);
  if ( normalized_type.derivation_count )
    return 0;
  aggregate_kind = normalized_type.kind_qualifiers & 0xF;
  if ( aggregate_kind != 10 && aggregate_kind != 12 )
    return 0;
  class_record = (SdsNominalRecordCandidate *)struct_descriptor(&normalized_type);
  if ( cxx_find_class_destructor(class_record) )
    return 1;
  member_scan = class_record;
  while ( 1 )
  {
    member_scan = next_base_class_record(member_scan);
    if ( !member_scan )
      break;
    if ( cxx_type_needs_destruction(&member_scan->type_header_18) )
      return 1;
  }
  member_scan = class_record;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class_14 != 'b' )
      break;
    if ( (member_scan->flags_08 & 0x2002000) == 0 && cxx_type_needs_destruction(&member_scan->type_header_18) )
      return 1;
  }
  return 0;
}
