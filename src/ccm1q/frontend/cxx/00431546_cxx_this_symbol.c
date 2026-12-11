/* 00431546 cxx_this_symbol (READ: IDA. Returns the first formal parameter of the active function when it is the implicit this variable.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a5a5c[] __asm__("DAT_004a5a5c");
SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");

SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void)
{
  SdsNominalRecordCandidate *cursor;

  if ( !current_function_symbol )
    return nullptr;
  cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_type);
  SdsNominalRecordCandidate *first_parameter = *next_parameter_record(&cursor, &cursor);
  if ( first_parameter->record_class_14 == 96 &&
       !lib_strcmp(first_parameter->name_prefix_30, ccm1q_ref_004a5a5c) )
    return cursor;
  return nullptr;
}
