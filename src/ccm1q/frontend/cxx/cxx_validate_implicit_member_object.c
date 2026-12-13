/* Checks whether a class member reference has a usable implicit object and reports a missing object. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int cxx_explicit_scope;
extern SdsClassLookupState cxx_class_depth;
extern SdsClassLookupState name_lookup_cache;
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_no_object_for_member[];
extern char identifier_text;
int __cdecl cxx_validate_implicit_member_object(SdsSymbol *member_record);

int __cdecl cxx_validate_implicit_member_object(SdsSymbol *member_record)
{
  if ( (member_record->flags & 0x400) != 0 )
    return 0;
  if ( (member_record->flags & 0x2000000) != 0 && !header_is_function(&member_record->type_header) )
    return 1;
  if ( cxx_explicit_scope
    || header_is_function(&member_record->type_header)
    || cxx_class_depth.depth == name_lookup_cache.depth && cxx_this_symbol() )
  {
    return 0;
  }
  report_error_with_text(str_no_object_for_member, (int)&identifier_text);
  return 1;
}
