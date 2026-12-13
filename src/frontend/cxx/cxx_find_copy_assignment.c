/* Searches operator= overloads for the class copy assignment signature. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_operator_2[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern int __cdecl cxx_matches_copy_signature(SdsSymbol *member, SdsSymbol *descriptor, int requested_formal_count);
SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor);

SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor)
{
  SdsSymbol *cursor;

  cursor = descriptor;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      return 0;
  }
  while ( lib_strcmp(cursor->name, str_operator_2) );
  lib_strcpy(&identifier_text, str_operator_2);
  while ( !cxx_matches_copy_signature(cursor, descriptor, 1) )
  {
    cursor = cxx_next_same_name_in_scope(cursor, 0);
    if ( !cursor )
      return 0;
  }
  return cursor;
}
