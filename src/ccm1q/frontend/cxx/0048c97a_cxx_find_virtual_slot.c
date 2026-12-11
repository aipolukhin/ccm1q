/* 0048c97a cxx_find_virtual_slot (READ: IDA. Finds the virtual slot of the matching function name and signature in one class.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");
int __cdecl cxx_find_virtual_slot(SdsNominalRecordCandidate *class_record, char *member_name, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_0048c97a");

int __cdecl cxx_find_virtual_slot(SdsNominalRecordCandidate *class_record, char *member_name, SdsTypeHeaderCandidate *requested_type)
{
  SdsNominalRecordCandidate *member;

  member = class_record;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class_14 != 'b' )
      break;
    if ( header_is_function(&member->type_header_18)
      && (member->flags_06 & 1) != 0
      && !lib_strcmp(member->name_prefix_30, member_name)
      && !cxx_compare_function_types(requested_type, &member->type_header_18, 8, 1) )
    {
      return *(const unsigned short *)&member->flags_04;
    }
  }
  return -1;
}
