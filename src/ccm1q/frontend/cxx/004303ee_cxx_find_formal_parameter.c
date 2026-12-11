/* 004303ee cxx_find_formal_parameter (READ: IDA. Indexes the formal parameter chain and can skip the hidden this entry, stopping at the parameter-list terminator.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_hidden_this_index[] __asm__("DAT_004a5a4c");
SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");

SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(
        int formal_index,
        const SdsTypeHeaderCandidate *function_type,
        unsigned int flags)
{
  int index = 0;
  BOOL skip_this = (flags & 8) != 0;
  SdsNominalRecordCandidate *parameter =
    (SdsNominalRecordCandidate *)ccm_function_descriptor((SdsTypeHeaderCandidate *)function_type);
  while ( 1 )
  {
    next_parameter_record(&parameter, &parameter);
    if ( parameter->record_class_14 == 's' )
      return nullptr;
    if ( skip_this && !lib_strcmp(parameter->name_prefix_30, str_hidden_this_index) )
      skip_this = 0;
    else if ( formal_index == index++ )
      return parameter;
  }
}
