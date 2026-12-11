/* 0041e9d0 cxx_virtual_base_offset (READ: IDA. Finds the offset stored for a virtual base in the class base-member sequence.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
int __cdecl cxx_virtual_base_offset(SdsNominalRecordCandidate *record, SdsNominalRecordCandidate *base_record) __asm__("FUN_0041e9d0");

int __cdecl cxx_virtual_base_offset(SdsNominalRecordCandidate *record, SdsNominalRecordCandidate *base_record)
{
  SdsNominalRecordCandidate *nested_base_type;
  int nested_offset;
  unsigned int requested_base_type;

  requested_base_type = ccm_function_descriptor(&base_record->type_header_18);
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( (record->flags_08 & 0x2000000) != 0 )
    {
      if ( ccm_function_descriptor(&record->type_header_18) == requested_base_type )
        return *(_DWORD *)&record->flags_04;
    }
    else
    {
      nested_base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
      nested_offset = cxx_virtual_base_offset(nested_base_type, base_record);
      if ( nested_offset != -1 )
        return nested_offset + *(_DWORD *)&record->flags_04;
    }
  }
  return -1;
}
