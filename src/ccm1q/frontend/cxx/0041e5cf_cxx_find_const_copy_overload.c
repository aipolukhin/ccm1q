/* 0041e5cf cxx_find_const_copy_overload (READ: IDA. Finds the matching copy operation with a const-qualified source parameter.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl cxx_matches_copy_signature(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int requested_formal_count) __asm__("FUN_0041e4db");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
SdsNominalRecordCandidate *__cdecl cxx_find_const_copy_overload(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int assignment_operation) __asm__("FUN_0041e5cf");

SdsNominalRecordCandidate *__cdecl cxx_find_const_copy_overload(
        SdsNominalRecordCandidate *member,
        SdsNominalRecordCandidate *descriptor,
        int assignment_operation)
{
  int requested_formal_count;
  SdsNominalRecordCandidate *formal_parameter;

  requested_formal_count = 1;
  if ( !assignment_operation && cxx_find_virtual_base_list(descriptor) )
    requested_formal_count = 2;
  do
  {
    if ( cxx_matches_copy_signature(member, descriptor, requested_formal_count) )
    {
      formal_parameter = cxx_find_formal_parameter(requested_formal_count - 1, &member->type_header_18, 8u);
      if ( !formal_parameter || (formal_parameter->type_header_18.kind_qualifiers & 0x40) != 0 )
        return member;
    }
    member = cxx_next_same_name_in_scope(member, 0);
  }
  while ( member );
  return nullptr;
}
