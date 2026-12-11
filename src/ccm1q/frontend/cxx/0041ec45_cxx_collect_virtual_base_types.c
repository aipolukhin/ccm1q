/* 0041ec45 cxx_collect_virtual_base_types (READ: IDA. Traverses nonvirtual base paths and records the virtual base types encountered.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
void __cdecl cxx_collect_virtual_base_types(SdsNominalRecordCandidate *record, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041ec45");

void __cdecl cxx_collect_virtual_base_types(
        SdsNominalRecordCandidate *record,
        SdsNominalRecordCandidate **visited,
        int *count)
{
  SdsNominalRecordCandidate *result;
  SdsNominalRecordCandidate *base;

  while ( 1 )
  {
    result = next_base_class_record(record);
    record = result;
    if ( !result )
      break;
    base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&result->type_header_18);
    if ( (record->flags_08 & 0x2000000) != 0 )
      cxx_visit_base_once(base, visited, count);
    else
      cxx_collect_virtual_base_types(base, visited, count);
  }
}
