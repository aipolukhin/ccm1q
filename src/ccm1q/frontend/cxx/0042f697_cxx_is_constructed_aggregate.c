/* 0042f697 cxx_is_constructed_aggregate (READ: IDA. Recognizes struct or union types with construction requirements from their flags, direct bases or recursively examined non-static members.) */
#include "ccm1q_raw.h"
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type) __asm__("FUN_0042f697");

int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type)
{
  SdsNominalRecordCandidate *aggregate;
  SdsNominalRecordCandidate *member;

  if ( !is_struct_or_union_type(type) )
    return 0;
  aggregate = (SdsNominalRecordCandidate *)struct_descriptor(type);
  if ( (aggregate->flags_08 & 0x10) != 0 || next_base_class_record(aggregate) )
    return 1;
  member = aggregate;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class_14 != 'b' )
      break;
    if ( (member->flags_08 & 0x2000000) == 0
      && (!member->name_prefix_30[0]
       && ((member->type_header_18.kind_qualifiers & 0xF) == 0xA || (member->type_header_18.kind_qualifiers & 0xF) == 0xC)
       || (member->flags_08 & 0x1800) != 0
       || cxx_is_constructed_aggregate(&member->type_header_18)) )
    {
      return 1;
    }
  }
  return 0;
}
