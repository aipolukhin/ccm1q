/* 0041ecda cxx_insert_virtual_base_pointer_members (READ: IDA. Traverses base paths and inserts one pointer member for each previously unseen virtual base.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_insert_virtual_pointer_member(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int *) __asm__("FUN_0041eaa1");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
void __cdecl cxx_insert_virtual_base_pointer_members(SdsNominalRecordCandidate *root_class, SdsNominalRecordCandidate **visited, int *count, SdsNominalRecordCandidate **insertion_point, int *pointer_bytes) __asm__("FUN_0041ecda");

void __cdecl cxx_insert_virtual_base_pointer_members(
        SdsNominalRecordCandidate *root_class,
        SdsNominalRecordCandidate **visited,
        int *count,
        SdsNominalRecordCandidate **insertion_point,
        int *pointer_bytes)
{
  SdsNominalRecordCandidate *result;
  SdsNominalRecordCandidate *base;

  while ( 1 )
  {
    result = next_base_class_record(root_class);
    root_class = result;
    if ( !result )
      break;
    base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&result->type_header_18);
    cxx_insert_virtual_base_pointer_members(base, visited, count, insertion_point, pointer_bytes);
    if ( (root_class->flags_08 & 0x2000000) != 0 && !cxx_visit_base_once(base, visited, count) )
      *insertion_point = cxx_insert_virtual_pointer_member(*insertion_point, base, pointer_bytes);
  }
}
