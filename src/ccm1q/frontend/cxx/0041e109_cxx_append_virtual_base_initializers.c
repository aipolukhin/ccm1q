/* 0041e109 cxx_append_virtual_base_initializers (READ: IDA. Walks direct bases and compiler-created virtual base records to append virtual base pointer initializers.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern void __cdecl cxx_append_virtual_base_pointer_assignment(SdsNodeCandidate **, int, SdsNominalRecordCandidate *, _DWORD *, unsigned int) __asm__("FUN_0041ef56");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
SdsNominalRecordCandidate *__cdecl cxx_append_virtual_base_initializers(int initializer_chain, int object_expression, SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *current_base, int base_offset) __asm__("FUN_0041e109");

SdsNominalRecordCandidate *__cdecl cxx_append_virtual_base_initializers(
        int initializer_chain,
        int object_expression,
        SdsNominalRecordCandidate *descriptor,
        SdsNominalRecordCandidate *current_base,
        int base_offset)
{
  unsigned int direct_base_type;
  SdsNominalRecordCandidate *result;
  unsigned int virtual_base_type;
  int direct_base_offset;
  int virtual_base_offset;
  SdsNominalRecordCandidate *record;

  record = current_base;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( (record->flags_08 & 0x2000000) != 0 )
    {
      cxx_append_virtual_base_pointer_assignment((SdsNodeCandidate **)initializer_chain, object_expression, descriptor, (_DWORD *)&record->type_header_18, base_offset + *(_DWORD *)&record->flags_04);
    }
    else
    {
      direct_base_offset = base_offset + *(_DWORD *)&record->flags_04;
      direct_base_type = ccm_function_descriptor(&record->type_header_18);
      cxx_append_virtual_base_initializers(initializer_chain, object_expression, descriptor, direct_base_type, direct_base_offset);
    }
  }
  record = current_base;
  while ( 1 )
  {
    next_member_record(&record, &record);
    if ( !record || record->record_class_14 != 98 )
      break;
    if ( !lib_strcmp(record->name_prefix_30, str_ivbp) )
    {
      do
      {
        cxx_append_virtual_base_pointer_assignment((SdsNodeCandidate **)initializer_chain, object_expression, descriptor, (_DWORD *)&record->type_header_18, base_offset + *(_DWORD *)&record->flags_04);
        next_member_record(&record, &record);
      }
      while ( record && record->record_class_14 == 98 && !lib_strcmp(record->name_prefix_30, str_ivbp) );
    }
  }
  result = descriptor;
  if ( current_base == descriptor )
  {
    result = cxx_find_virtual_base_list(descriptor);
    record = result;
    if ( result )
    {
      while ( 1 )
      {
        result = (SdsNominalRecordCandidate *)next_member_record(&record, &record);
        if ( !record )
          break;
        result = (SdsNominalRecordCandidate *)record->record_class_14;
        if ( result != (SdsNominalRecordCandidate *)98 )
          break;
        if ( !lib_strcmp(record->name_prefix_30, str_vbas) )
        {
          virtual_base_offset = *(_DWORD *)&record->flags_04;
          virtual_base_type = ccm_function_descriptor(&record->type_header_18);
          cxx_append_virtual_base_initializers(initializer_chain, object_expression, descriptor, virtual_base_type, virtual_base_offset);
        }
      }
    }
  }
  return result;
}
