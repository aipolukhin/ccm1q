/* 00461194 cxx_probe_class_operator_new (READ: IDA. Finds viable class operator new overloads by their first formal parameter and counts the remaining formals.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *cxx_operator_new_candidate __asm__("DAT_004b875c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_operator_new_004a8520[] __asm__("s_operator_new_004a8520");
extern int cxx_operator_new_lookup_result __asm__("DAT_004b8764");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern SdsTypeHeaderCandidate *cxx_operator_new_base_path __asm__("DAT_004b8760");
extern int cxx_operator_new_access __asm__("DAT_004b8758");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
int __cdecl cxx_probe_class_operator_new(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00461194");

int __cdecl cxx_probe_class_operator_new(SdsTypeHeaderCandidate *type_header)
{
  int marked_count;
  SdsNominalRecordCandidate *formal_parameter;
  SdsNominalRecordCandidate *class_record;
  SdsNominalRecordCandidate *record;

  class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
  cxx_operator_new_candidate = nullptr;
  lib_strcpy(&identifier_text, str_operator_new_004a8520);
  cxx_operator_new_lookup_result = cxx_find_member_in_class(class_record, &record, &cxx_operator_new_base_path, &cxx_operator_new_access, 0);
  if ( cxx_operator_new_lookup_result < 0 )
    return -1;
  do
  {
    if ( cxx_count_function_parameters(&marked_count, &record->type_header_18, 8u) == 1 )
    {
      formal_parameter = cxx_find_formal_parameter(0, &record->type_header_18, 8u);
      if ( types_assignable(&formal_parameter->type_header_18.kind_qualifiers, sizeof_result_type, 0) )
      {
        cxx_operator_new_candidate = record;
        return 0;
      }
    }
    record = cxx_next_same_name_in_scope(record, 0);
  }
  while ( record );
  return 1;
}
