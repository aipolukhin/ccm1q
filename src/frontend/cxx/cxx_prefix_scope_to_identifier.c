/* Prepends class scope names and separators to the current identifier text. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *, const char *);
extern char identifier_text;
extern char __cdecl cxx_append_identifier_component(char *);
extern char str_qualified_friend_separator[];
char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);

char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope)
{
  char original_name[256];
  lib_strcpy(original_name, &identifier_text);
  identifier_text = 0;
  for ( int index = 0; index < scope->depth; ++index )
  {
    cxx_append_identifier_component(scope->scopes[index]->name);
    cxx_append_identifier_component(str_qualified_friend_separator);
  }
  return cxx_append_identifier_component(original_name);
}
