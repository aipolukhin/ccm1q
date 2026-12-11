/* 0041e866 cxx_search_base_offset (READ: IDA. Walks base records to compute the offset path to a requested base.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int *, int *) __asm__("FUN_0041e748");
extern int __cdecl ccm_missing_template_diagnostic(char *Format, int) __asm__("FUN_00492f70");
extern char str_bcl_off_virtual_base_offset_pro[] __asm__("s_bcl_off:_virtual_base_offset_pro_004a442c");
int __cdecl cxx_search_base_offset(SdsNominalRecordCandidate *most_derived_class, SdsNominalRecordCandidate *search_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e866");

int __cdecl cxx_search_base_offset(
        SdsNominalRecordCandidate *most_derived_class,
        SdsNominalRecordCandidate *search_class,
        SdsNominalRecordCandidate *base_record,
        int *fixed_offset,
        int *virtual_pointer_offset)
{
  int nested_offset;
  int subclass_offset;
  SdsNominalRecordCandidate *record;
  SdsNominalRecordCandidate *nested_base_class;

  record = search_class;
  do
  {
    while ( 1 )
    {
      record = next_base_class_record(record);
      if ( !record )
        return -1;
      nested_base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
      if ( (record->flags_08 & 0x2000000) != 0 )
        break;
      if ( record == base_record )
        return *(_DWORD *)&record->flags_04;
      subclass_offset = cxx_search_base_offset(most_derived_class, nested_base_class, base_record, fixed_offset, virtual_pointer_offset);
      if ( subclass_offset != -1 )
        return subclass_offset + *(_DWORD *)&record->flags_04;
    }
    subclass_offset = cxx_search_base_offset(most_derived_class, nested_base_class, base_record, fixed_offset, virtual_pointer_offset);
  }
  while ( subclass_offset == -1 );
  if ( *fixed_offset == -1 )
  {
    subclass_offset += cxx_base_offset(most_derived_class, record, fixed_offset, virtual_pointer_offset);
    if ( *fixed_offset != -1 )
    {
      *fixed_offset += cxx_base_offset(nested_base_class, base_record, &nested_offset, nullptr);
      if ( nested_offset != -1 )
        ccm_missing_template_diagnostic(str_bcl_off_virtual_base_offset_pro, nested_offset);
    }
  }
  return subclass_offset;
}
