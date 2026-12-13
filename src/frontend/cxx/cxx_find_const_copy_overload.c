/* Finds the matching copy operation with a const-qualified source parameter. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl cxx_matches_copy_signature(SdsSymbol *member, SdsSymbol *descriptor, int requested_formal_count);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
SdsSymbol *__cdecl cxx_find_const_copy_overload(SdsSymbol *member, SdsSymbol *descriptor, int assignment_operation);

SdsSymbol *__cdecl cxx_find_const_copy_overload(
        SdsSymbol *member,
        SdsSymbol *descriptor,
        int assignment_operation)
{
  int requested_formal_count;
  SdsSymbol *formal_parameter;

  requested_formal_count = 1;
  if ( !assignment_operation && cxx_find_virtual_base_list(descriptor) )
    requested_formal_count = 2;
  do
  {
    if ( cxx_matches_copy_signature(member, descriptor, requested_formal_count) )
    {
      formal_parameter = cxx_find_formal_parameter(requested_formal_count - 1, &member->type_header, 8u);
      if ( !formal_parameter || (formal_parameter->type_header.kind_qualifiers & CCM1Q_TYPE_CONST) != 0 )
        return member;
    }
    member = cxx_next_same_name_in_scope(member, 0);
  }
  while ( member );
  return 0;
}
