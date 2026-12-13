/* Finds viable class operator new overloads by their first formal parameter and counts the remaining formals. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *cxx_operator_new_candidate;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_operator_new_2[];
extern int cxx_operator_new_lookup_result;
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern SdsTypeHeader *cxx_operator_new_base_path;
extern int cxx_operator_new_access;
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsTypeHeader *sizeof_result_type;
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
int __cdecl cxx_probe_class_operator_new(SdsTypeHeader *type_header);

int __cdecl cxx_probe_class_operator_new(SdsTypeHeader *type_header)
{
  int marked_count;
  SdsSymbol *formal_parameter;
  SdsSymbol *class_record;
  SdsSymbol *record;

  class_record = (SdsSymbol *)ccm_function_descriptor(type_header);
  cxx_operator_new_candidate = 0;
  lib_strcpy(&identifier_text, str_operator_new_2);
  cxx_operator_new_lookup_result = cxx_find_member_in_class(class_record, &record, &cxx_operator_new_base_path, &cxx_operator_new_access, 0);
  if ( cxx_operator_new_lookup_result < 0 )
    return -1;
  do
  {
    if ( cxx_count_function_parameters(&marked_count, &record->type_header, 8u) == 1 )
    {
      formal_parameter = cxx_find_formal_parameter(0, &record->type_header, 8u);
      if ( types_assignable(&formal_parameter->type_header.kind_qualifiers, sizeof_result_type, 0) )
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
