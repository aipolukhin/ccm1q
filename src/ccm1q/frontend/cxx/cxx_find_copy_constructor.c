/* Searches constructor overloads for the class copy construction signature. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern int __cdecl cxx_matches_copy_signature(SdsSymbol *member, SdsSymbol *descriptor, int requested_formal_count);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor);

SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor)
{
  SdsSymbol *member;
  int requested_formal_count;

  member = first_constructor_record(descriptor);
  if ( !member )
    return 0;
  requested_formal_count = 1;
  if ( cxx_find_virtual_base_list(descriptor) )
    requested_formal_count = 2;
  do
  {
    if ( cxx_matches_copy_signature(member, descriptor, requested_formal_count) )
      return member;
    member = cxx_next_same_name_in_scope(member, 0);
  }
  while ( member );
  return 0;
}
