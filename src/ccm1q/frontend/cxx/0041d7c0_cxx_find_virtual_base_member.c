/* 0041d7c0 cxx_find_virtual_base_member (READ: IDA. Finds a base-class member record for the given virtual base type.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_member(SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *base_type) __asm__("FUN_0041d7c0");

SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_member(SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *base_type)
{
  SdsNominalRecordCandidate *cursor;

  cursor = cxx_find_virtual_base_list(descriptor);
  if ( !cursor )
    return nullptr;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 'b' )
      break;
    if ( !lib_strcmp(cursor->name_prefix_30, str_vbas) && (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18) == base_type )
      return cursor;
  }
  return nullptr;
}
