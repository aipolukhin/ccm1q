/* 0048d2a1 cxx_base_has_virtual_table_mark (READ: IDA. Recursively checks class bases for the virtual-table marker.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
int __cdecl cxx_base_has_virtual_table_mark(SdsNominalRecordCandidate *record) __asm__("FUN_0048d2a1");

int __cdecl cxx_base_has_virtual_table_mark(SdsNominalRecordCandidate *record)
{
  SdsNominalRecordCandidate *base_type;

  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
    if ( (base_type->flags_08 & 0x20) != 0 || cxx_base_has_virtual_table_mark(base_type) )
      return 1;
  }
  return 0;
}
