/* 0041d89a cxx_find_virtual_base_pointer (READ: IDA. Looks for the compiler-created virtual base pointer by the pointed-to record type.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_pointer(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *base_type) __asm__("FUN_0041d89a");

SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_pointer(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *base_type)
{
  unsigned int base_type_referent;
  SdsNominalRecordCandidate *cursor;

  base_type_referent = ccm_function_descriptor(&base_type->type_header_18);
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 'b' )
      break;
    if ( !lib_strcmp(cursor->name_prefix_30, str_ivbp) && ccm_function_descriptor(&cursor->type_header_18) == base_type_referent )
      return cursor;
  }
  return nullptr;
}
