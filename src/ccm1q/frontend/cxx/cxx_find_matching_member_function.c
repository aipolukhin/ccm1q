/* Looks up a name in a class and selects the overload that matches the input function parameter types. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *, SdsTypeHeader *type_header, int, int);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *lookup_class, SdsTypeHeader *requested_type);

SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *lookup_class, SdsTypeHeader *requested_type)
{
  SdsTypeHeader requested_copy;
  SdsSymbol *overload;

  overload = cxx_find_nested_tag(lookup_class, 0);
  if ( !header_is_function(requested_type) || !overload || !header_is_function(&overload->type_header) )
    return overload;
  copy_words8((unsigned int *)&requested_copy, (const unsigned int *)requested_type);
  do
  {
    if ( !cxx_compare_function_types(&overload->type_header, &requested_copy, 10, 0) )
      return overload;
    overload = cxx_next_same_name_in_scope(overload, 0);
  }
  while ( overload );
  return 0;
}
